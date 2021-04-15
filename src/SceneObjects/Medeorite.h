#ifndef __MEDEORITE_H__
#define __MEDEORITE_H__

#include "../scene/scene.h"
#include "Particle.h"

class MedeoriteObject
{
public:
	MedeoriteObject(Scene* scene, Material* mat, vec3f pos, vec3f dir, vec3f sCMin,
		vec3f sCMax, vec3f eCMin, vec3f eCMax, double Eforce, int minL, int maxL,
		int nEmit, int maxNParticles, double maxS, double minS)
		: scene(scene), material(mat), position(pos), direction(dir.normalize()), startColorMin(sCMin), endColorMin(eCMin),
		startColorMax(sCMax),endColorMax(eCMax), force(vec3f(Eforce, Eforce, Eforce)), minLife(minL), maxLife(maxL),
		numEmit(nEmit), maxNumParticles(maxNParticles), maxSpeed(maxS), minSpeed(minS){
		
		yaw = atan2(direction[0], -direction[2]);
		yawVar = PI/4;
		float projectionLength = sqrt(direction[0]*direction[0] + direction[2]*direction[2]);
		pitch = atan2(direction[1], projectionLength);
		pitchVar = PI/4;
		speed = (maxSpeed) / 2;
		speedVar = (maxSpeed - minSpeed) / 2;
		emitVar = int(numEmit / 4);
		life = maxLife;
		lifeVar = int((maxLife - minLife) / 4);
		startColor = (startColorMax + startColorMin)/2;
		startColorVar = (startColorMax - startColorMin) / 4;
		endColor = (endColorMax+ endColorMin)/2;
		endColorVar = (endColorMax - endColorMin) / 4;
	}
	bool addParticle();
	bool updateParticle(Particle* particle);
	void iteration();
	void emit();

	// Super sloppy and set everything to be public
private:
	Scene* scene;
	Material* material;
	vec3f position;
	vec3f direction;
	vec3f startColorMin;
	vec3f startColorMax;
	vec3f endColorMin;
	vec3f endColorMax;
	vec3f force;
	int minLife;
	int maxLife;
	int numEmit;
	int maxNumParticles;
	double maxSpeed;
	double minSpeed;

	// TRANSFORMATION INFO
	float yaw, yawVar; // YAW AND VARIATION
	float pitch, pitchVar; // PITCH AND VARIATION
	float speed, speedVar;
	// Particle
	list<Particle*> m_ParticlePool;
	int emitVar; // EMITS PER FRAME AND VARIATION
	int life, lifeVar; // LIFE COUNT AND VARIATION
	vec3f startColor, startColorVar; // CURRENT COLOR OF PARTICLE
	vec3f endColor, endColorVar; // CURRENT COLOR OF PARTICLE
};
#endif // __MEDEORITE_H__

