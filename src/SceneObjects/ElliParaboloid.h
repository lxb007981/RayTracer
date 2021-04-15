#ifndef __ELLIPARABOLOID_H__
#define __ELLIPARABOLOID_H__

#include "../scene/scene.h"

class ElliParaboloid
	: public MaterialSceneObject
{
public:
	ElliParaboloid(Scene* scene, Material* mat)
		: MaterialSceneObject(scene, mat)
	{
	}

	virtual bool intersectLocal(const ray& r, isect& i) const;
	virtual bool hasBoundingBoxCapability() const { return false; }
	
};

#endif // __ELLIPARABOLOID_H__
