#ifndef __LIGHT_H__
#define __LIGHT_H__

#include "scene.h"
//const double PI = 3.141592653589793238463;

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
	char    getName() { return name; }

protected:
	Light( Scene *scene, const vec3f& col, char name )
		: SceneElement( scene ), color( col ), distanceScale(1.0), name(name) {}

	vec3f 		color;
	double		distanceScale;
	char		name;
};

class DirectionalLight
	: public Light
{
public:
	DirectionalLight( Scene *scene, const vec3f& orien, const vec3f& color )
		: Light( scene, color, 'D' ), orientation( orien ){}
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
		: Light( scene, color, 'P' ), 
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
	vec3f	getPosition() { return position; }

protected:
	vec3f position;
	double		constantAttenuationCoeff;
	double		linearAttenuationCoeff;
	double		quadraticAttenuationCoeff;
};




class SpotLight
	: public Light
{
public:
	SpotLight(Scene* scene, const vec3f& pos, const vec3f& dir, const vec3f& edgeplace, const vec3f& color)
		: Light(scene, color, 'S'), position(pos), direction(dir) {
		// I don't know what the edgeplace means, why is it a vector instead of an angle?
		cosEdgeAngle = cos(double(edgeplace[0])/180 * PI); //(edgeplace-pos)*dir/ dir.length()/(edgeplace-pos).length();
		//printf("position %.3f %.3f %.3f \n", pos[0], pos[1], pos[2]);
		//printf("direction %.3f %.3f %.3f \n", dir[0], dir[1], dir[2]);
		//printf("edgeplace %.3f %.3f %.3f \n", edgeplace[0], edgeplace[1], edgeplace[2]);
		//printf("color is %.2f %.2f %.2f \n", color[0], color[1], color[2]);
		//printf("cosine is %.3f\n", cosEdgeAngle);
	}
	virtual vec3f shadowAttenuation(const vec3f& P) const;
	virtual double distanceAttenuation(const vec3f& P) const;
	virtual vec3f getColor(const vec3f& P) const;
	virtual vec3f getDirection(const vec3f& P) const;


protected:
	vec3f 		direction;
	vec3f		position;
	double		cosEdgeAngle;
	virtual void setDistAtteCoeff(double constant, double linear, double quadratic);
};

// Gary did not realize that Warn Point Light could simply be a child of Point light source...
// But now they are saparate entities. Should be fine... My coding is bad & messy anyway.
class WarnPointLight
	: public Light
{
public:
	WarnPointLight(Scene* scene, const vec3f& pos, const vec3f& dir, const vec3f& color, double constant = 0.0, double linear = 0.0, double quadratic = 0.0, int gamma=1)
		: Light(scene, color, 'W'), position(pos), direction(dir),
		constantAttenuationCoeff(constant),
		linearAttenuationCoeff(linear),
		quadraticAttenuationCoeff(quadratic),
		gamma(gamma){}
	virtual vec3f shadowAttenuation(const vec3f& P) const;
	virtual double distanceAttenuation(const vec3f& P) const;
	virtual vec3f getColor(const vec3f& P) const;
	virtual vec3f getDirection(const vec3f& P) const;
	void  setGamma(int g) { gamma = g; }

protected:
	vec3f 		direction;
	vec3f		position;
	int			gamma;
	double		constantAttenuationCoeff;
	double		linearAttenuationCoeff;
	double		quadraticAttenuationCoeff;
	
	virtual void setDistAtteCoeff(double constant, double linear, double quadratic);
};

#endif // __LIGHT_H__