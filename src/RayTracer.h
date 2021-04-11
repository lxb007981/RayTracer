#ifndef __RAYTRACER_H__
#define __RAYTRACER_H__

// The main ray tracer.

#include "scene/scene.h"
#include "scene/ray.h"

class RayTracer
{
public:
    RayTracer();
    ~RayTracer();

    vec3f trace( Scene *scene, double x, double y );
	vec3f traceRay( Scene *scene, const ray& r, const vec3f& thresh, int depth, double lastMaterialIndex);

	void getBuffer( unsigned char *&buf, int &w, int &h );
	double aspectRatio();
	void traceSetup( int w, int h );
	void traceLines( int start = 0, int stop = 10000000 );
	void tracePixel( int i, int j );

	void loadBackground(char* iname);
	bool loadScene( char* fn );
	bool sceneLoaded();
	void setDistAtteCoeff(double constant, double linear, double quadratic);
	void setAmbientCoeff(double ambientCoeff);
	void setLightDistance(double distanceScale);


private:
	vec3f getBackgroundPixel(double x, double y);
	unsigned char *buffer;
	unsigned char* background;
	int buffer_width, buffer_height;
	int bufferSize;
	int background_height, background_width;
	Scene *scene;
	bool m_bSceneLoaded;
};

#endif // __RAYTRACER_H__
