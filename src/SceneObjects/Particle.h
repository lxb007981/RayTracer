#ifndef __TPARTICLE_H__
#define __TPARTICLE_H__

#include "../scene/scene.h"

class Particle
	:public MaterialSceneObject
{
public:
	Particle(Scene* scene, Material* mat): MaterialSceneObject(scene, mat) {};
	void setPos(vec3f position) { pos = position; }
	void setPrevPos(vec3f position) { prevPos = position; }
	void setDir(vec3f direction) { dir = direction; }
	void setColor(vec3f col) { 
		color = col;
		material->kd = color;
		material->ka = color;
	}
	void setPrevColor(vec3f col) { prevColor = col; }
	void setLife(int l) { life = l; }
	void setDeltaColor(vec3f delta) { deltaColor = delta; }

	vec3f getPos() { return pos; }
	vec3f getPrevPos() { return prevPos; }
	vec3f getDir() { return dir; }
	vec3f getColor() { return color; }
	vec3f getPrevColor() { return prevColor; }
	int getLife() { return life; }
	vec3f getDeltaColor() { return deltaColor; }

	TransformNode* getTransform(){
		TransformNode* transform = & scene->transformRoot;		
		mat4f transformation(
			vec4f(0.02, 0.0, 0.0, pos[0]),
			vec4f(0.0, 0.02, 0.0, pos[1]),
			vec4f(0.0, 0.0, 0.02, pos[2]),
			vec4f(0.0, 0.0, 0.0, 1.0));
		return transform->createChild(transformation);
	}

	virtual bool intersectLocal(const ray& r, isect& i) const;
	void getTextureCoords(const isect& i, const vec3f& P, double& u, double& v) const override;
	virtual bool hasBoundingBoxCapability() const { return true; }

	virtual BoundingBox ComputeLocalBoundingBox()
	{
		BoundingBox localbounds;
		localbounds.min = vec3f(-1.0f, -1.0f, -1.0f);
		localbounds.max = vec3f(1.0f, 1.0f, 1.0f);
		return localbounds;
	}

private:
	vec3f pos; // CURRENT POSITION
	vec3f prevPos; // PREVIOUS POSITION
	vec3f dir; // CURRENT DIRECTION WITH SPEED
	int   life; // HOW LONG IT WILL LAST
	vec3f color; // CURRENT COLOR OF PARTICLE
	vec3f prevColor; // LAST COLOR OF PARTICLE
	vec3f deltaColor; // CHANGE OF COLOR
};
#endif // __MEDEORITE_H__

