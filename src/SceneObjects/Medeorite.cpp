#include <cmath>

#include "Medeorite.h"
#include "Particle.h"

double RandomNum() {
	return (double)rand() / RAND_MAX;
}

vec3f RotationToDirection(double pitch, double yaw)
{
	vec3f direction(-sin(yaw) * cos(pitch), sin(pitch), cos(pitch) * cos(yaw));
	return direction;
}

void MedeoriteObject::iteration() {
	position += direction * speed;
	if (m_ParticlePool.size() != 0) {
		list<Particle*>::iterator it;
		for (it = m_ParticlePool.begin(); it != m_ParticlePool.end(); it++) {
			updateParticle(*it);
		}
	}
	// emit new particles
	emit();
}

void MedeoriteObject::emit() {
	int thisTimeEmit = numEmit + RandomNum() * emitVar;
	for (int i = 0; i < thisTimeEmit; i++) {
		bool reachedMax = addParticle();
		if (reachedMax) break;
	}
}

bool MedeoriteObject::addParticle()
{
	if (m_ParticlePool.size() > maxNumParticles) { return false; }
	
	Particle * newParticle = new Particle(scene, material);
	//particle -> setTransform(transform);
	
	// set position to the comet head position
	newParticle ->setPos(position);
	newParticle ->setPrevPos(position);

	// set starting direction
	double particleYaw = yaw + yawVar * (RandomNum()-0.5);
	double particlePitch = pitch + pitchVar * (RandomNum()-0.5);
	vec3f particleDirection = RotationToDirection(particlePitch, particleYaw);
	// multiply in the speed factor, particle cannot be faster than speed of medeorite
	double particleSpeed = speed - speedVar * RandomNum();
	newParticle->setDir(particleDirection * particleSpeed);

	// set life span: life can only be smaller than medeorite life
	newParticle -> setLife(life - (int)((float)lifeVar * RandomNum()));

	// set color
	vec3f pstart = startColor + startColorVar * (RandomNum()-0.5);
	vec3f pend = endColor + endColorVar * (RandomNum()-0.5);
	newParticle -> setColor(pstart);
	newParticle -> setPrevPos(pstart);
	// set color delta
	newParticle -> setDeltaColor((pend - pstart) / (double)newParticle->getLife());
	
	// set transform in scene
	newParticle -> setTransform(newParticle->getTransform());

	m_ParticlePool.push_back(newParticle);
	scene -> add(newParticle);
	return true;
}

bool MedeoriteObject::updateParticle(Particle* particle)
{
	// if this was a valid particle
	if (particle != NULL && particle->getLife() > 0)
	{
		// save the old position
		particle->setPrevPos(particle -> getPos());
		// calculate the new position, with direction and force
		particle->setPos(particle->getPos() + particle-> getDir() + force);
		// save the old color and get the new color
		particle->setPrevColor(particle->getColor());
		particle->setColor(particle->getColor()+particle->getDeltaColor());
		particle->setLife(particle->getLife()-1);// IT IS A CYCLE OLDER
		particle->setTransform(particle->getTransform());
		return true;
	}
	else if (particle != NULL && particle->getLife() == 0)
	{
		// remove it in pool, remove it from scene and destruct it
		m_ParticlePool.remove(particle);
		scene->remove(particle);
		return false;
	}
}