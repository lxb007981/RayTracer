#ifndef __LIGHT_H__
#define __LIGHT_H__

#include "scene.h"

class Light
	: public SceneElement
{
public:
	virtual vec3f shadowAttenuation(const vec3f& P) const = 0;
	virtual double distanceAttenuation( const vec3f& P ) const = 0;
	virtual vec3f getColor( const vec3f& P ) const = 0;
	virtual vec3f getDirection( const vec3f& P ) const = 0;
	virtual void setDistAtteCoeff(double constant, double linear, double quadratic) = 0;
	void	setDistanceScale(double scale) { distanceScale = scale; }
	

protected:
	Light( Scene *scene, const vec3f& col )
		: SceneElement( scene ), color( col ), distanceScale(1.0) {}

	vec3f 		color;
	double		distanceScale;
};

class DirectionalLight
	: public Light
{
public:
	DirectionalLight( Scene *scene, const vec3f& orien, const vec3f& color )
		: Light( scene, color ), orientation( orien ) {}
	virtual vec3f shadowAttenuation(const vec3f& P) const;
	virtual double distanceAttenuation( const vec3f& P ) const;
	virtual vec3f getColor( const vec3f& P ) const;
	virtual vec3f getDirection( const vec3f& P ) const;
	

protected:
	vec3f 		orientation;
	virtual void setDistAtteCoeff(double constant, double linear, double quadratic);
};

class PointLight
	: public Light
{
public:
	PointLight( Scene *scene, const vec3f& pos, const vec3f& color, double constant = 0.0, double linear= 0.0, double quadratic = 0.0)
		: Light( scene, color ), 
		position( pos ),
		constantAttenuationCoeff(constant),
		linearAttenuationCoeff(linear),
		quadraticAttenuationCoeff(quadratic)
	{}
	virtual vec3f shadowAttenuation(const vec3f& P) const;
	virtual double distanceAttenuation( const vec3f& P ) const;
	virtual vec3f getColor( const vec3f& P ) const;
	virtual vec3f getDirection( const vec3f& P ) const;
	virtual void setDistAtteCoeff(double constant, double linear, double quadratic);

protected:
	vec3f position;
	double		constantAttenuationCoeff;
	double		linearAttenuationCoeff;
	double		quadraticAttenuationCoeff;
};

#endif // __LIGHT_H__
