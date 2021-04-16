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
	// This is the correct recursive method, but too slow.
	// medeorite itself does not move, only the flames move
	//position += direction * speed;
	
	if (m_ParticlePool.size() != 0) {
		list<Particle*>::iterator it;
		for (it = m_ParticlePool.begin(); it != m_ParticlePool.end();) {
			updateParticleRecursive(*it++); // removing elements while traversing the list. so increase it first
		}
	}
	// emit new particles
	emit();
	

	
	//emit();
	timestep += 1;
}

void MedeoriteObject::emit() {
	int thisTimeEmit = numEmit + RandomNum() * emitVar;
	for (int i = 0; i < thisTimeEmit; i++) {
		bool hasCapacity = addParticleRecursive();
		if (!hasCapacity) break;
	}
}

bool MedeoriteObject::addParticle()
{
	if (m_ParticlePool.size() > maxNumParticles) { return false; }

	Particle* newParticle = new Particle(scene, material);

	// set position to the comet head position
	// comet head position is the ball of radius
	vec3f bornPosition = samplePointsAround(position, radius);
	double particleYaw = yaw + yawVar * (RandomNum() - 0.5);
	double particlePitch = pitch + pitchVar * (RandomNum() - 0.5);
	vec3f particleDirection = RotationToDirection(particlePitch, particleYaw);
	// multiply in the speed factor, particle cannot be faster than speed of medeorite
	double particleSpeed = (speed - speedVar * RandomNum()) / 2;
	newParticle->setDir(particleDirection * particleSpeed);

	newParticle->setPos(bornPosition+ timestep*newParticle->getDir());
	newParticle->setPrevPos(bornPosition + (timestep-1)*newParticle->getDir());

	// set life span: life can only be smaller than medeorite life
	newParticle->setLife(life - (int)((float)lifeVar * RandomNum()));

	// set color
	vec3f pstart = startColor + startColorVar * (RandomNum() - 0.5);
	vec3f pend = endColor + endColorVar * (RandomNum() - 0.5);
	vec3f deltaColor = (pend - pstart) / (double)newParticle->getLife();

	newParticle->setColor(pstart+ timestep*deltaColor);
	newParticle->setPrevColor(pstart + (timestep-1)*deltaColor);
	
	newParticle->setDeltaColor(deltaColor);

	// set transform in scene
	newParticle->setTransform(newParticle->getTransform());
	m_ParticlePool.push_back(newParticle);
	scene->add(newParticle);
	return true;
}


bool MedeoriteObject::addParticleRecursive()
{
	if (m_ParticlePool.size() > maxNumParticles) { return false; }
	
	Particle * newParticle = new Particle(scene, material);
	//particle -> setTransform(transform);
	
	// set position to the comet head position
	// comet head position is the ball of radius

	vec3f bornPosition = samplePointsAround(position, radius);
	newParticle ->setPos(bornPosition);
	newParticle ->setPrevPos(bornPosition);

	// set starting direction
	double particleYaw = yaw + yawVar * (RandomNum()-0.5);
	double particlePitch = pitch + pitchVar * (RandomNum()-0.5);
	vec3f particleDirection = RotationToDirection(particlePitch, particleYaw);
	// multiply in the speed factor, particle cannot be faster than speed of medeorite
	double particleSpeed = (speed - speedVar * RandomNum())/2;
	newParticle->setDir(particleDirection * particleSpeed);

	// set life span: life can only be smaller than medeorite life
	newParticle -> setLife(life - (int)((float)lifeVar * RandomNum()));

	// set color
	vec3f pstart = startColor + startColorVar * (RandomNum()-0.5);
	vec3f pend = endColor + endColorVar * (RandomNum()-0.5);
	newParticle -> setColor(pstart);
	newParticle -> setPrevColor(pstart);
	vec3f deltaColor = (pend - pstart) / (double)newParticle->getLife();
	newParticle -> setDeltaColor(deltaColor);
	
	// set transform in scene
	newParticle -> setTransform(newParticle->getTransform());

	m_ParticlePool.push_back(newParticle);
	scene -> add(newParticle);
	return true;
}

// update particle is for recursive and the correct way of implementation, but too slow.
bool MedeoriteObject::updateParticleRecursive(Particle* particle)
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
		vec3f newColor = particle->getColor() + particle->getDeltaColor();
		particle->setColor(newColor);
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