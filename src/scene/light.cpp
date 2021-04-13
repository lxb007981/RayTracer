#include <cmath>

#include "light.h"

double DirectionalLight::distanceAttenuation( const vec3f& P ) const
{
	// distance to light is infinite, so f(di) goes to 0.  Return 1.
	return 1.0;
}


vec3f DirectionalLight::shadowAttenuation( const vec3f& P ) const
{
    // YOUR CODE HERE:
    // You should implement shadow-handling code here.
	vec3f res = getColor(P);			//light
	vec3f direction = getDirection(P);	//from point to light
	vec3f currentPoint = P;				//point to be shaded
	ray r = ray(currentPoint, direction);	// from point to light source 
	isect intersect;
	while (scene->intersect(r, intersect))
	{
		currentPoint = r.at(intersect.t);
		r = ray(currentPoint, direction);
		res = prod(res, intersect.getMaterial().kt);
		if (res.iszero()) {
			return res;
		}
	}
	return res;
}

vec3f DirectionalLight::getColor( const vec3f& P ) const
{
	// Color doesn't depend on P 
	return color;
}

vec3f DirectionalLight::getDirection( const vec3f& P ) const
{
	return -orientation;
}

void DirectionalLight::setDistAtteCoeff(double constant, double linear, double quadratic)
{
	return;
}

double PointLight::distanceAttenuation( const vec3f& P ) const
{
	// YOUR CODE HERE
	double dSquare = vec3f(P - position).length_squared();
	double d = sqrt(dSquare) ;
	double attenuation = constantAttenuationCoeff + linearAttenuationCoeff * d * distanceScale + quadraticAttenuationCoeff * dSquare * pow(distanceScale,2);
	// You'll need to modify this method to attenuate the intensity 
	// of the light based on the distance between the source and the 
	// point P.  For now, I assume no attenuation and just return 1.0
	if (attenuation == 0.0) {
		return 1.0;
	}
	else {
		return min(1.0, 1.0 / attenuation);
	}
}

vec3f PointLight::getColor( const vec3f& P ) const
{
	// Color doesn't depend on P 
	return color;
}

vec3f PointLight::getDirection( const vec3f& P ) const
{
	return (position - P).normalize();
}

void PointLight::setDistAtteCoeff(double constant, double linear, double quadratic)
{
	constantAttenuationCoeff = constant;
	linearAttenuationCoeff = linear;
	quadraticAttenuationCoeff = quadratic;
}


vec3f PointLight::shadowAttenuation(const vec3f& P) const
{
    // YOUR CODE HERE:
    // You should implement shadow-handling code here.
	vec3f res = getColor(P);			//light
	vec3f direction = getDirection(P);	//from point to light
	vec3f currentPoint = P;				//point to be shaded
	ray r = ray(currentPoint, direction);	// from point to light source 
	isect intersect;
	double distance = (P - position).length();	
	while (scene->intersect(r, intersect))
	{
		distance -= intersect.t;	
		if (distance <= RAY_EPSILON) {	// go behind the light source
			return res;
		}
		currentPoint = r.at(intersect.t);
		r = ray(currentPoint, direction);
		res = prod(res, intersect.getMaterial().kt);
		if (res.iszero()) {
			return res;
		}
	}
	return res;
}



double SpotLight::distanceAttenuation(const vec3f& P) const
{
	// distance to light is infinite, so f(di) goes to 0.  Return 1.
	// although does not attenuate with distance, does attenuate with angles, so implement it here
	vec3f lightToPoint = (P - position).normalize();
	double cosAngle = lightToPoint.dot(direction.normalize());
	//printf("real angle, %.3f", cosAngle);
	if (cosAngle < cosEdgeAngle) {
		return 0.0;
	}
	else {
		// set power = 2 t0 avoid sign of cosine problem.
		return abs(cosAngle);
	}
}


vec3f SpotLight::shadowAttenuation(const vec3f& P) const
{
	// YOUR CODE HERE:
	// You should implement shadow-handling code here.
	vec3f res = getColor(P);			//light
	vec3f direction = getDirection(P);	//from point to light
	vec3f currentPoint = P;				//point to be shaded
	ray r = ray(currentPoint, direction);	// from point to light source
	isect intersect;
	while (scene->intersect(r, intersect))
	{
		currentPoint = r.at(intersect.t);
		r = ray(currentPoint, direction);
		res = prod(res, intersect.getMaterial().kt);
		if (res.iszero()) {
			return res;
		}
	}
	return res;
}

vec3f SpotLight::getColor(const vec3f& P) const
{
	// Color doesn't depend on P 
	return color;
}

vec3f SpotLight::getDirection(const vec3f& P) const
{
	return -direction;
}

void SpotLight::setDistAtteCoeff(double constant, double linear, double quadratic)
{
	return;
}


double WarnPointLight::distanceAttenuation(const vec3f& P) const
{
	// YOUR CODE HERE
	double dSquare = vec3f(P - position).length_squared();
	double d = sqrt(dSquare);
	double attenuation = constantAttenuationCoeff + linearAttenuationCoeff * d * distanceScale + quadraticAttenuationCoeff * dSquare * pow(distanceScale, 2);
	// You'll need to modify this method to attenuate the intensity 
	// of the light based on the distance between the source and the 
	// point P.  For now, I assume no attenuation and just return 1.0
	if (attenuation == 0.0) {
		return 1.0;
	}
	else {
		return min(1.0, 1.0 / attenuation);
	}
}

vec3f WarnPointLight::getColor(const vec3f& P) const
{
	// Color depends on P in Warn's model
	vec3f Lprime = (position - P).normalize();
	double intensity = max(0.0, -(direction.normalize()).dot(Lprime));
	return color * pow(intensity, gamma);
}

vec3f WarnPointLight::getDirection(const vec3f& P) const
{
	return (position - P).normalize();
}

void WarnPointLight::setDistAtteCoeff(double constant, double linear, double quadratic)
{
	constantAttenuationCoeff = constant;
	linearAttenuationCoeff = linear;
	quadraticAttenuationCoeff = quadratic;
}


vec3f WarnPointLight::shadowAttenuation(const vec3f& P) const
{
	// YOUR CODE HERE:
	// You should implement shadow-handling code here.
	vec3f res = getColor(P);			//light
	vec3f direction = getDirection(P);	//from point to light
	vec3f currentPoint = P;				//point to be shaded
	ray r = ray(currentPoint, direction);	// from point to light source 
	isect intersect;
	double distance = (P - position).length();
	while (scene->intersect(r, intersect))
	{
		distance -= intersect.t;
		if (distance <= RAY_EPSILON) {	// go behind the light source
			return res;
		}
		currentPoint = r.at(intersect.t);
		r = ray(currentPoint, direction);
		res = prod(res, intersect.getMaterial().kt);
		if (res.iszero()) {
			return res;
		}
	}
	return res;
}