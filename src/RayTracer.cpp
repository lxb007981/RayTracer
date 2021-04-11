// The main ray tracer.

#include <Fl/fl_ask.h>

#include "RayTracer.h"
#include "scene/light.h"
#include "scene/material.h"
#include "scene/ray.h"
#include "fileio/read.h"
#include "fileio/parse.h"
#include "ui/TraceUI.h"
#include "fileio/bitmap.h"

extern TraceUI* traceUI;
// Trace a top-level ray through normalized window coordinates (x,y)
// through the projection plane, and out into the scene.  All we do is
// enter the main ray-tracing method, getting things started by plugging
// in an initial ray weight of (0.0,0.0,0.0) and an initial recursion depth of 0.
vec3f RayTracer::trace( Scene *scene, double x, double y )
{
    ray r( vec3f(0,0,0), vec3f(0,0,0) );
    scene->getCamera()->rayThrough( x,y,r );
	double threshold = traceUI->getThreshold();
	return traceRay( scene, r, vec3f(threshold, threshold, threshold), 0 , 1.0).clamp();
}

// Do recursive ray tracing!  You'll want to insert a lot of code here
// (or places called from here) to handle reflection, refraction, etc etc.
vec3f RayTracer::traceRay( Scene *scene, const ray& r, 
	const vec3f& thresh, int depth, double lastMaterialIndex )
{
	isect i;

	if( scene->intersect( r, i ) ) {
		// YOUR CODE HERE

		const Material& m = i.getMaterial();
		vec3f color = m.shade(scene, r, i);
		if (depth >= traceUI->getDepth() || color < thresh) {
			return color;
		}
		vec3f currentP = r.at(i.t);
		vec3f V = -r.getDirection();
		vec3f N = i.N;
		if (!m.kr.iszero())
		{//reflection
			vec3f R = 2 * (N * V) * N - (V);	
			ray reflectionRay = ray(currentP, R);
			color += prod(m.kr, traceRay(scene, reflectionRay, thresh, depth + 1, lastMaterialIndex));
		}
		if (!m.kt.iszero())
		{//refraction
			vec3f NBar;
			double newIndex;
			if (N * V < 0) {
				//ray leaving an object
				NBar = -N;
				newIndex = 1.0;
			}
			else {
				//ray enter an object
				NBar = N;
				newIndex = m.index;
			}
			double indexRatio = lastMaterialIndex / newIndex;
			double N_dot_I = NBar * V;
			double determinant = 1 - indexRatio * indexRatio * (1 - N_dot_I * N_dot_I);
			if (determinant < 0.0)
			{
				//total reflection
			}
			else
			{
				vec3f TBar = (indexRatio * N_dot_I - sqrt(determinant)) * NBar - indexRatio * V;
				ray refractedRay = ray(currentP, TBar);
				color += prod(m.kt, traceRay(scene, refractedRay, thresh, depth + 1, newIndex));
			}
			
		}
		// An intersection occured!  We've got work to do.  For now,
		// this code gets the material for the surface that was intersected,
		// and asks that material to provide a color for the ray.  

		// This is a great place to insert code for recursive ray tracing.
		// Instead of just returning the result of shade(), add some
		// more steps: add in the contributions from reflected and refracted
		// rays.
		return color;
		 
	
	} else {
		// No intersection.  This ray travels to infinity, so we color
		// it according to the background color, which in this (simple) case
		// is just black.
		
		if (traceUI->getEnableBackground() && background)
		{
			Camera* camera = scene->getCamera();
			vec3f u = camera->getU();
			vec3f v = camera->getV();
			vec3f look = camera->getLook();
			vec3f direction = r.getDirection();
			double z = direction * look;	//projection
			double x = direction * u / z;
			double y = direction * v / z;
			x += 0.5;
			y += 0.5;
			return getBackgroundPixel(x, y);
		}
		else
		{ 
			return vec3f(0.0, 0.0, 0.0); 
		}
	}
}

RayTracer::RayTracer()
{
	buffer = NULL;
	buffer_width = buffer_height = 256;
	scene = NULL;
	background = NULL;
	background_width = -1;
	background_height = -1;
	m_bSceneLoaded = false;
}


RayTracer::~RayTracer()
{
	delete [] buffer;
	delete scene;
}

void RayTracer::getBuffer( unsigned char *&buf, int &w, int &h )
{
	buf = buffer;
	w = buffer_width;
	h = buffer_height;
}

double RayTracer::aspectRatio()
{
	return scene ? scene->getCamera()->getAspectRatio() : 1;
}

bool RayTracer::sceneLoaded()
{
	return m_bSceneLoaded;
}

void RayTracer::loadBackground(char* iname)
{
	unsigned char* data = NULL;
	data = readBMP(iname, background_width, background_height);
	if (data) {
		if (background) delete[] background;
		background = data;
	}
}

vec3f RayTracer::getBackgroundPixel(double x, double y) {
// x, y vary from 0 to 1
	int xCoord = int(x * background_width);
	int yCoord = int(y * background_height);

	if (xCoord < 0) {
		xCoord = 0;
	}
	if (xCoord > background_width) {
		xCoord = background_width;
	}
	if (yCoord < 0) {
		yCoord = 0;
	}
	if (yCoord > background_height) {
		yCoord = background_height;
	}

	double r = background[(yCoord * background_width + xCoord) * 3];
	double g = background[(yCoord * background_width + xCoord) * 3 + 1];
	double b = background[(yCoord * background_width + xCoord) * 3 + 2];
	return vec3f(r, g, b) / 255;
}

bool RayTracer::loadScene( char* fn )
{
	try
	{
		scene = readScene( fn );
	}
	catch( ParseError pe )
	{
		fl_alert( "ParseError: %s\n", pe );
		return false;
	}

	if( !scene )
		return false;
	
	buffer_width = 256;
	buffer_height = (int)(buffer_width / scene->getCamera()->getAspectRatio() + 0.5);

	bufferSize = buffer_width * buffer_height * 3;
	buffer = new unsigned char[ bufferSize ];
	
	// separate objects into bounded and unbounded
	scene->initScene();
	
	// Add any specialized scene loading code here
	
	m_bSceneLoaded = true;

	return true;
}

void RayTracer::traceSetup( int w, int h )
{
	if( buffer_width != w || buffer_height != h )
	{
		buffer_width = w;
		buffer_height = h;

		bufferSize = buffer_width * buffer_height * 3;
		delete [] buffer;
		buffer = new unsigned char[ bufferSize ];
	}
	memset( buffer, 0, w*h*3 );
}

void RayTracer::traceLines( int start, int stop )
{
	vec3f col;
	if( !scene )
		return;

	if( stop > buffer_height )
		stop = buffer_height;

	for( int j = start; j < stop; ++j )
		for( int i = 0; i < buffer_width; ++i )
			tracePixel(i,j);
}

void RayTracer::tracePixel( int i, int j )
{
	vec3f col;

	if( !scene )
		return;

	double x = double(i)/double(buffer_width);
	double y = double(j)/double(buffer_height);

	col = trace( scene,x,y );

	unsigned char *pixel = buffer + ( i + j * buffer_width ) * 3;

	pixel[0] = (int)( 255.0 * col[0]);
	pixel[1] = (int)( 255.0 * col[1]);
	pixel[2] = (int)( 255.0 * col[2]);
}

void RayTracer::setDistAtteCoeff(double constant, double linear, double quadratic) {
	if (!m_bSceneLoaded) { return; }
	scene->setDistAtteCoeff(constant, linear, quadratic);
}

void RayTracer::setLightDistance(double distanceScale) {
	if (!m_bSceneLoaded) { return; }
	scene->setLightDistance(distanceScale);
}

void RayTracer::setAmbientCoeff(double ambientCoeff) {
	if (!m_bSceneLoaded) { return; }
	scene->setAmbientCoeff(ambientCoeff);
}