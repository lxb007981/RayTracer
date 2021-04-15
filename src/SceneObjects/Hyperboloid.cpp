#include <cmath>
#include "Hyperboloid.h"

bool Hyperboloid::intersectLocal(const ray& r, isect& i) const
{
	vec3f Rd = r.getDirection();
	vec3f Ro = r.getPosition();
	// A = E = 1, H = J = -1
	double Xo = Ro[0], Yo = Ro[1], Zo = Ro[2];
	double Xd = Rd[0], Yd = Rd[1], Zd = Rd[2];
	double Aq = Xd * Xd + Yd * Yd - Zd * Zd;
	double Bq = 2 * (Xo * Xd + Yo * Yd - Zd * Zo);
	double Cq = Xo * Xo + Yo * Yo - Zo * Zo - 1;
	double t;
	if (Aq == 0.0) {
		t = -Cq / Bq;
	}
	else{
		double discriminant = Bq * Bq - 4 * Aq * Cq;
		if (discriminant < 0.0) {
			return false;
		}

		discriminant = sqrt(discriminant);

		double t1 = (-Bq + discriminant) / (2 * Aq);
		double t0 = (-Bq - discriminant) / (2 * Aq);
		t = t0 >= RAY_EPSILON ? t0 : t1;

		if (t <= RAY_EPSILON) {
			return false;
		}
		i.obj = this;
	}
	i.t = t;
	vec3f P = r.at(t);
	i.N = vec3f(P[0], P[1], -P[2]).normalize();

	//normal should be for the surface facing the ray
	if (Rd.dot(i.N) > 0)
	{
		i.N = -i.N;
	}
	return true;

}