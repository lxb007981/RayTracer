#ifndef __BOX_H__
#define __BOX_H__

#include "../scene/scene.h"

class Box
	: public MaterialSceneObject
{
public:
	Box( Scene *scene, Material *mat)
		: MaterialSceneObject( scene, mat)
	{
	}

	virtual bool intersectLocal( const ray& r, isect& i ) const;
	void getTextureCoords(const isect& i, const vec3f& P, double& u, double& v) const override;
	virtual bool hasBoundingBoxCapability() const { return true; }
    virtual BoundingBox ComputeLocalBoundingBox()
    {
        BoundingBox localbounds;
        localbounds.max = vec3f(0.5, 0.5, 0.5);
		localbounds.min = vec3f(-0.5, -0.5, -0.5);
        return localbounds;
    }
};

#endif // __BOX_H__
