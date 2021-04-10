#include <cmath>
#include <assert.h>

#include "Box.h"

bool Box::intersectLocal( const ray& r, isect& i ) const
{
	// YOUR CODE HERE:
    // Add box intersection code here.
	// it currently ignores all boxes and just returns false.
	float Tnear = -1e8;
	float Tfar = 1e8;

	vec3f o = r.getPosition();
	vec3f d = r.getDirection();

	for (int i = 0; i < 3; i++) {
		if (d[i] == 0 && (o[i] < -0.5-RAY_EPSILON || o[i]-RAY_EPSILON>0.5)) {
			// ray parallel to the box and not inside the box
			return false;
		}
		else {
			// ray not parallel to the plane
			float T1 = (-0.5 - o[i]) / d[i];
			float T2 = (0.5 - o[i]) / d[i];
			// swap the two
			if (T1 > T2) {
				float temp = T1;
				T1 = T2;
				T2 = temp;
			}
			if (T1 > Tnear) {
				Tnear = T1;
			}
			if (T2 < Tfar) {
				Tfar = T2;
			}
			if (Tnear > Tfar) { return false; }
			if (Tfar < RAY_EPSILON) { return false; }
		}
	}
	i.obj = this;
	i.t = Tnear;

	// intersection point
	vec3f ets = r.at(Tnear);
	
	if (ets[0] < -0.5+ RAY_EPSILON) {
		i.N = vec3f(-1.0, 0.0, 0.0);
	}else if (ets[0] > 0.5 - RAY_EPSILON){
		i.N = vec3f(1.0, 0.0, 0.0);
	}
	else if (ets[1] < -0.5 + RAY_EPSILON) {
		i.N = vec3f(0.0, -1.0, 0.0);
	}
	else if (ets[1] > 0.5 - RAY_EPSILON) {
		i.N = vec3f(0.0, 1.0, 0.0);
	}
	else if (ets[2] < -0.5 + RAY_EPSILON) {
		i.N = vec3f(0.0, 0.0, -1.0);
	}
	else {
		i.N = vec3f(0.0, 0.0, 1.0);
	}
	return true;
}
