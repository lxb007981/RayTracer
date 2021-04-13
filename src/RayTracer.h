#ifndef __RAYTRACER_H__
#define __RAYTRACER_H__

// The main ray tracer.

#include "scene/scene.h"
#include "scene/ray.h"
#include "vecmath/vecmath.h"
#include <vector>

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
	void setWarnPointGamma(int g);

	void setAdaptiveSuper(bool val);
	void setSuperSample(bool val);
	void setJitter(bool val);
	void setAntialiasingSamples(int samples);
	vector<vec3f> antialiasPoints(int i, int j, int width, int height);
	void adaptSquare(double x1, double y1, double x2, double y2, vector<vec3f> corners, int depth, int* total, vec3f* resultcol);
	
	void setSoftShadow(bool val) { softShadow = val;};
	void setMotionBlur(bool val) { motionBlur = val; };
	void setGlossyReflection(bool val) { glossyReflection = val; };
	void setDepthOfField(bool val) { depthOfField = val; };
	void setFocalLength(double val) { focalLength = val; };
	void setApertureSize(int val) { apertureSize = val; };

private:
	unsigned char *buffer;
	unsigned char* background;
	int buffer_width, buffer_height;
	int bufferSize;
	int samples;
	int background_height, background_width;
	Scene *scene;
	bool m_bSceneLoaded;
	bool adaptiveSuper;
	bool superSample;
	bool jitter;
	int  gamma;

	bool softShadow;
	bool motionBlur;
	bool glossyReflection;
	bool depthOfField;
	double focalLength;
	int apertureSize;

	vec3f getBackgroundPixel(double x, double y);
};

#endif // __RAYTRACER_H__
