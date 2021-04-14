#include <cmath>

#include "Square.h"


bool Square::intersectLocal( const ray& r, isect& i ) const
{
	vec3f p = r.getPosition();
	vec3f d = r.getDirection();

	//  z=0 ray parallel to squared box
	// this says that the box lies on x-y plane
	if( d[2] == 0.0 ) {
		return false;
	}

	double t = -p[2]/d[2];

	if( t <= RAY_EPSILON ) {
		return false;
	}

	vec3f P = r.at( t );

	// the two edges of suares are -0.5, positive 0.5
	if( P[0] < -0.5 || P[0] > 0.5 ) {	
		return false;
	}

	if( P[1] < -0.5 || P[1] > 0.5 ) {	
		return false;
	}

	i.obj = this;
	i.t = t;
	if( d[2] > 0.0 ) {
		i.N = vec3f( 0.0, 0.0, -1.0 );
	} else {
		i.N = vec3f( 0.0, 0.0, 1.0 );
	}
	return true;
}
void Square::getTextureCoords(const isect& i, const vec3f& P, double& u, double& v)const {
	vec3f position = transform->globalToLocalCoords(P);
	u = position[0] + 0.5;
	v = position[1] + 0.5;
}