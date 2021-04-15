#ifndef __HYPERBOLOID_H__
#define __HYPERBOLOID_H__

#include "../scene/scene.h"

class Hyperboloid
	: public MaterialSceneObject
{
public:
	Hyperboloid(Scene* scene, Material* mat)
		: MaterialSceneObject(scene, mat)
	{
	}
	virtual bool intersectLocal(const ray& r, isect& i) const;
	virtual bool hasBoundingBoxCapability() const { return false; }

};

#endif // __HYPERBOLOID_H__