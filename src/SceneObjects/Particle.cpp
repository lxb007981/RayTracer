#include <cmath>

#include "Particle.h"


// make a copy of sphere to be particle
// don't know why simply particle inheriting sphere does not work.
// strictly follows slide 6/17 pf "ray tracing details"
bool Particle::intersectLocal(const ray& r, isect& i) const
{
	vec3f v = -r.getPosition();
	double b = v.dot(r.getDirection());
	double discriminant = b * b - v.dot(v) + 1;

	if (discriminant < 0.0) {
		return false;
	}

	// calculate t2= -b+sqrt(b^2-4ac)/2a
	// notice how from the object point;s of view the ray sign is inverted
	// resulting in the minus b instead of b. And this t2 is further scaled down b 2.
	// but does not matter because it is only testing intersection, not calculating the intersection point.
	discriminant = sqrt(discriminant);
	double t2 = b + discriminant;

	if (t2 <= RAY_EPSILON) {
		return false;
	}

	i.obj = this;

	double t1 = b - discriminant;

	if (t1 > RAY_EPSILON) {
		i.t = t1;
		i.N = r.at(t1).normalize();
	}
	else {
		i.t = t2;
		i.N = r.at(t2).normalize();
	}

	return true;
}

void Particle::getTextureCoords(const isect& i, const vec3f& P, double& u, double& v)const {
	vec3f Sn = i.N;
	vec3f Sp(0, 0, 1);
	vec3f Se(1, 0, 0);
	double phi = acos(-Sn * Sp);
	v = phi / PI;
	double theta = acos((Se * Sn) / sin(phi)) / 2 / PI;
	u;
	if ((Sp.cross(Se)) * Sn > 0) {
		u = theta;
	}
	else {
		u = 1 - theta;
	}
}