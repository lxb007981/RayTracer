// The main ray tracer.

#include <Fl/fl_ask.h>

#include "RayTracer.h"
#include "scene/light.h"
#include "scene/material.h"
#include "scene/ray.h"
#include "fileio/read.h"
#include "fileio/parse.h"
#include "ui/TraceUI.h"
#include <stdlib.h>
#include "fileio/bitmap.h"

extern TraceUI* traceUI;
// Trace a top-level ray through normalized window coordinates (x,y)
// through the projection plane, and out into the scene.  All we do is
// enter the main ray-tracing method, getting things started by plugging
// in an initial ray weight of (0.0,0.0,0.0) and an initial recursion depth of 0.
vec3f RayTracer::trace( Scene *scene, double x, double y )
{
    ray r( vec3f(0,0,0), vec3f(0,0,0) );
	double threshold = traceUI->getThreshold();

	if (!depthOfField) { 
		scene->getCamera()->rayThrough(x, y, r); 
		return traceRay(scene, r, vec3f(threshold, threshold, threshold), 0, 1.0).clamp();
	}
	else {
		// recalculate the supposed ray
		scene->getCamera()->rayThrough(x, y, r);
		vec3f oEP = r.getPosition();
		vec3f oRD = r.getDirection();
		// first calculate the focal points
		vec3f lookDir = scene->getCamera()->getLookDirection(x, y);
		vec3f rayOrigin = scene->getCamera()->getEye();
		vec3f focalPoint = rayOrigin + focalLength*1.5 * lookDir;

		// add bluring by preturbing the eye within the aperture
		vec3f col(0, 0, 0);
		int numBlur = 3;
		vec3f u = scene->getCamera()->getU();
		vec3f v = scene->getCamera()->getV();
		for (int i = 0; i < numBlur; i++) {
			double a = rand() / (double)RAND_MAX;
			double b = rand() / (double)RAND_MAX;
			vec3f preturbedEye = rayOrigin +  u*a*apertureSize/double(buffer_width)*36 + v*b*apertureSize/double(buffer_height)*36;
			ray tempr(vec3f(0, 0, 0), vec3f(0, 0, 0));
			tempr = ray(preturbedEye, (focalPoint - preturbedEye).normalize());
			vec3f nEP = tempr.getPosition();
			vec3f nRD = tempr.getDirection();
			//printf("original VS New ray P %.3f %.3f %.3f VS %.3f %.3f %.3f \n", oEP[0], oEP[1], oEP[2], nEP[0], nEP[1], nEP[2]);
			//printf("original VS New ray D %.3f %.3f %.3f VS %.3f %.3f %.3f \n", oRD[0], oRD[1], oRD[2], nRD[0], nRD[1], nRD[2]);
			col += traceRay(scene, tempr, vec3f(threshold, threshold, threshold), 0, 1.0).clamp();
		}
		col = col / double(numBlur);
		return col;
	}
}

// Do recursive ray tracing!  You'll want to insert a lot of code here
// (or places called from here) to handle reflection, refraction, etc etc.
vec3f RayTracer::traceRay( Scene *scene, const ray& r, 
	const vec3f& thresh, int depth, double lastMaterialIndex )
{
	isect i;

	if( scene->intersect( r, i ) ) {
		// YOUR CODE HERE
		if (traceUI->getEnableBumpMap() && traceUI->normalLoaded()) {
			double v, u;
			vec3f position = r.at(i.t);
			i.obj->getTextureCoords(i, position, u, v);
			i.N = getNormalPixel(u, v).normalize();
		}
		const Material& m = i.getMaterial();
		vec3f color = m.shade(scene, r, i, softShadow);
		if (depth >= traceUI->getDepth() || color < thresh) {
			return color;
		}
		vec3f currentP = r.at(i.t);
		vec3f V = -r.getDirection();
		vec3f N = i.N;
		//printf(" Kr %.2f %.2f %.2f Kt %.2f %.2f %.2f glossy %d\n", m.kr[0], m.kr[1], m.kr[2], m.kt[0], m.kt[1], m.kt[2], glossyReflection);
		
		double fresnelReflected = 1.0;
		double fresnelRefracted = 1.0;
		//Calculate cosI between ray and normal.
		double cosI = V.dot(N);
		bool fresnelEnabled = traceUI->getEnableFresnel();
		if (fresnelEnabled&& !m.kr.iszero() && !m.kt.iszero()) {
			fresnelReflected = computeFresnelCoeff(cosI, lastMaterialIndex, m.index);
			fresnelRefracted = 1.0 - fresnelReflected;
		}
		if (!m.kr.iszero())
		{//reflection	
			if (!glossyReflection) {
				vec3f R = 2 * (cosI) * N - (V);
				ray reflectionRay = ray(currentP, R);
				color += fresnelReflected * prod(m.kr, traceRay(scene, reflectionRay, thresh, depth + 1, lastMaterialIndex));
			}
			else {
				// instead of one ray, shoot five rays of reflection
				// This is only activated when depth != 0
				vec3f reflection(0, 0, 0);
				vec3f baseR = 2 * (cosI) * N - (V);
				for (int i = 0; i < 5; i++) {
					vec3f R = sampleFromHemisphere(baseR, N, m.kr[0]);
					ray reflectionRay = ray(currentP, R);
					reflection += fresnelReflected * prod(m.kr, traceRay(scene, reflectionRay, thresh, depth + 1, lastMaterialIndex));
				}
				color += reflection / 5;
			}
		}
		if (!m.kt.iszero())
		{//refraction
			vec3f NBar;
			double newIndex;
			if (cosI < 0) {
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
				if (!glossyReflection) {
					color += fresnelRefracted * prod(m.kt, traceRay(scene, refractedRay, thresh, depth + 1, newIndex));
				}
				else {
					// instead of one ray, shoot five rays of reflection
					// This is only activated when depth != 0
					vec3f refraction(0, 0, 0);
					for (int i = 0; i < 5; i++) {
						vec3f R = sampleFromHemisphere(TBar, NBar, m.kt[0]);
						ray refractionRay = ray(currentP, R);
						refraction += fresnelRefracted * prod(m.kt, traceRay(scene, refractionRay, thresh, depth + 1, newIndex));
					}
					color += refraction / 5;
				}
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
double RayTracer::computeFresnelCoeff(double cosI, double lastIndex, double currentIndex) {
	double ni, nt;
	if (cosI < 0.0) {//leaving
		ni = lastIndex;
		nt = 1.0;
		cosI =  -cosI;
	}
	else {
		//entering
		ni = lastIndex;
		nt = currentIndex;
	}
	double ratio = ni / nt;
	double cosThetaT = max(0.0, sqrt(1.0 - ratio * ratio * (1.0 - (cosI * cosI))));

	if (abs(cosThetaT) < RAY_EPSILON) {
		//Total internal reflection.
		return 1.0;
	}
	/*
	double niCosI = ni * cosI;
	double ntCosThetaT = nt * cosThetaT;
	double ntCosI = nt * cosI;
	double niCosThetaT = ni * cosThetaT;

	//Fresnel equations.
	double reflectionPerpendicular = (niCosI - ntCosThetaT) / (niCosI + ntCosThetaT);
	double reflectionParallel = (ntCosI - niCosThetaT) / (ntCosI + niCosThetaT);
	double fresnelReflected = (reflectionPerpendicular * reflectionPerpendicular + reflectionParallel * reflectionParallel) / 2.0;
	*/

	//Schlick's approximation.
	double r0 = pow(((ni - nt) / (ni + nt)), 2.0);
	double fresnelReflected = r0 + (1.0 - r0) * pow(1.0 - cosI, 5.0);
	return fresnelReflected;
}
RayTracer::RayTracer()
{
	buffer = NULL;
	buffer_width = buffer_height = 256;
	scene = NULL;
	adaptiveSuper = false;
	superSample = false;
	jitter = false;
	samples = 1;
	background = NULL;
	texture = NULL;
	normal = NULL;
	texture_height = -1;
	texture_width = -1;
	background_width = -1;
	background_height = -1;
	m_bSceneLoaded = false;

	softShadow = false;
	motionBlur = false;
	glossyReflection = false;
	depthOfField = false;
	focalLength = 1.0;
	apertureSize = 1;
}


RayTracer::~RayTracer()
{
	if (buffer) delete[] buffer;
	if (background) delete[] background;
	if (texture) delete[] texture;
	if (normal) delete[] normal;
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

bool RayTracer::loadBackground(char* iname)
{
	unsigned char* data = NULL;
	data = readBMP(iname, background_width, background_height);
	if (data) {
		if (background) delete[] background;
		background = data;
		return true;
	}
	return false;
}

bool RayTracer::loadTexture(const char* iname)
{
	unsigned char* data = NULL;
	data = readBMP(iname, texture_width, texture_height);
	if (data!=NULL) {
		if (texture) { delete[] texture; }
		texture = data;
		return true;
	}
	return false;
}

bool RayTracer::loadNormal(char* iname)
{
	unsigned char* data = NULL;
	int width, height;
	data = readBMP(iname, width, height);
	if (width != texture_width || height != texture_height) {
		fl_alert("Size doesn't match!");
		return false;
	}
	if (data) {
		if (normal) delete[] normal;
		normal = data;
		return true;
	}
}

vec3f RayTracer::getTexturePixel(double x, double y) {
	// x, y vary from 0 to 1
	int xCoord = int(x * texture_width);
	int yCoord = int(y * texture_height);

	if (xCoord < 0) {
		xCoord = 0;
	}
	if (xCoord >= texture_width) {
		xCoord = texture_width - 1;
	}
	if (yCoord < 0) {
		yCoord = 0;
	}
	if (yCoord >= texture_height) {
		yCoord = texture_height - 1;
	}
	
	unsigned int base = (yCoord * texture_width + xCoord) * 3;
	double r = texture[base];
	double g = texture[base + 1];
	double b = texture[base + 2];
	return vec3f(r, g, b) / 255.0;
}


vec3f RayTracer::getSolidTexturePixel(vec3f position, bool wood) {
	
	// Checkerboard texture
	if (!wood) {
		double Sx = 0.2;
		double Sy = 0.2;
		double Sz = 0.2;
		int jump = (int(position[0] / Sx) + int(position[1] / Sy) + int(position[2] / Sz)) % 2;
		if (jump == 0) return vec3f(0.0, 0.0, 0.0);
		else return vec3f(1.0, 1.0, 1.0);
	}
	else {
		// Wood Texture
		mat4f rotation = mat4f::rotate(vec3f(1, 1, 1), PI / 3);
		vec4f homoposition(position[0], position[1], position[2], 1);
		homoposition = rotation * homoposition;
		position[0] = homoposition[0] / homoposition[3];
		position[1] = homoposition[1] / homoposition[3];
		position[2] = homoposition[2] / homoposition[3];
		double radiuss = sqrt(pow(position[0], 2) + pow(position[1], 2));
		double theta;
		if (position[2] == 0) {
			theta = PI / 2;
		}
		else {
			theta = atan(pow(radiuss, 2) / position[2]);
		}
		double content = radiuss / 0.5 + 2 * sin(theta / 2 + 2 * position[2]);
		int ring = (int(content)) % 2;
		vec3f lightBark(139, 69, 19);
		vec3f darkBark(160, 82, 45);
		vec3f result = lightBark + (darkBark - lightBark) * double(ring);
		return result / 255.0;
	}
}



vec3f RayTracer::getNormalPixel(double x, double y)
{
	// x, y vary from 0 to 1
	int xCoord = int(x * texture_width);
	int yCoord = int(y * texture_height);

	if (xCoord < 0) {
		xCoord = 0;
	}
	if (xCoord >= texture_width) {
		xCoord = texture_width - 1;
	}
	if (yCoord < 0) {
		yCoord = 0;
	}
	if (yCoord >= texture_height) {
		yCoord = texture_height - 1;
	}

	unsigned int base = (yCoord * texture_width + xCoord) * 3;
	double r = normal[base];
	double g = normal[base + 1];
	double b = normal[base + 2];
	return vec3f(r, g, b);
}
vec3f RayTracer::getNormalPixel(unsigned int xCoord, unsigned int yCoord)
{
	if (xCoord < 0) {
		xCoord = 0;
	}
	if (xCoord >= texture_width) {
		xCoord = texture_width - 1;
	}
	if (yCoord < 0) {
		yCoord = 0;
	}
	if (yCoord >= texture_height) {
		yCoord = texture_height - 1;
	}

	unsigned int base = (yCoord * texture_width + xCoord) * 3;
	double r = normal[base];
	double g = normal[base + 1];
	double b = normal[base + 2];
	return vec3f(r, g, b);
}


vec3f RayTracer::getBackgroundPixel(double x, double y) {
// x, y vary from 0 to 1
	int xCoord = int(x * background_width);
	int yCoord = int(y * background_height);

	if (xCoord < 0) {
		xCoord = 0;
	}
	if (xCoord >= background_width) {
		xCoord = background_width - 1;
	}
	if (yCoord < 0) {
		yCoord = 0;
	}
	if (yCoord >= background_height) {
		yCoord = background_height - 1;
	}

	unsigned int base = (yCoord * background_width + xCoord) * 3;
	double r = background[base];
	double g = background[base + 1];
	double b = background[base + 2];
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

bool RayTracer::loadHeightMap(char* fn)
{
	try
	{
		scene = readHeight(fn);
	}
	catch (ParseError pe)
	{
		fl_alert("ParseError: %s\n", pe);
		return false;
	}

	if (!scene)
		return false;

	buffer_width = 256;
	buffer_height = (int)(buffer_width / scene->getCamera()->getAspectRatio() + 0.5);

	bufferSize = buffer_width * buffer_height * 3;
	buffer = new unsigned char[bufferSize];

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
	//memset(buffer, 0, buffer_width * buffer_height * 3);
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
	vec3f col(0.0, 0.0, 0.0);

	if( !scene )
		return;

	//double x = double(i)/double(buffer_width);
	//double y = double(j)/double(buffer_height);
	
	vector<vec3f> sampledPoints;
	vector<vec3f> sampledPointsColor;
	sampledPoints = antialiasPoints(i, j, buffer_width, buffer_height);
	for (auto itr = sampledPoints.begin(); itr != sampledPoints.end(); itr++) {
		vec3f point = trace(scene, (*itr)[0], (*itr)[1]);
		sampledPointsColor.push_back(point);
		col += point;
	}
	if (!adaptiveSuper) { 
		// super sampling or jittering
		col = col / sampledPoints.size();
	}
	else {
		// adaptive super sampling. 
		// FUCK C++ FUCK PROGRAMMING
		// I AM NOT A CS STUDENT CANNOT USE NATIVE INBUILT MATRIX LIBRARY OR CONFIGURATION DOES NOT PASS THROUGH!
		double x1 = double(i) / double(buffer_width);
		double y1 = double(j) / double(buffer_height);
		double x2 = (double(i)+1) / double(buffer_width);
		double y2 = (double(j)+1) / double(buffer_height);
		int total = 4; // four already calculated and summed to col before if-else clause.
		adaptSquare(x1, y1, x2, y2, sampledPointsColor, 2, &total, &col); // max depth equals to 2
		col /= total;
		if (samples == 5) { //for visualization of sampling pattern in adaptive Super Sampling
			col[0] = double(1) / 20.0 * double(total);
			col[1] = double(1) / 20.0 * double(total);
			col[2] = double(1) / 20.0 * double(total);
			col.clamp();
		}
	}


	if (!motionBlur) {
		unsigned char* pixel = buffer + (i + j * buffer_width) * 3;
		pixel[0] = (int)(255.0 * col[0]);
		pixel[1] = (int)(255.0 * col[1]);
		pixel[2] = (int)(255.0 * col[2]);
	}
	else {
		// for leniency of coding, objects only moving left and right
		int movements = (int)(buffer_width/12);
		unsigned char* currentPixel = buffer + (i + j * buffer_width) * 3;
		unsigned char* endPixel = min(buffer + (i + j * buffer_width) * 3+ 3*movements,
			buffer + (buffer_width + j * buffer_width) * 3);
		int real_movements = (int)((endPixel - currentPixel)/3);
		//unsigned char* startPixel = max(buffer, buffer + (i + j * buffer_width) * 3 - 3 * i * movements);
		//unsigned char* endPixel = max(buffer + bufferSize, buffer + (i + j * buffer_width) * 3 + 3 * i * movements));
		for (unsigned char* pixel = currentPixel; pixel< endPixel; pixel+=3){
			pixel[0] += (int)(255.0 * col[0] / double(real_movements));
			pixel[1] += (int)(255.0 * col[1] / double(real_movements));
			pixel[2] += (int)(255.0 * col[2] / double(real_movements));
		}
	}
}

// x1, y1, coordinate of the left bottom 
// x2, y2, coordinate of the right top
// vec3f lb, vec3f rb, vec3f lt, vec3f rt
void RayTracer::adaptSquare(double x1, double y1, double x2, double y2, vector<vec3f> corners, int depth, int* total, vec3f* resultcol) {
	// calculate difference of corner points
	double rmin = 1.0, rmax = 0.0, bmin = 1.0, bmax = 0.0, gmin = 1.0, gmax = 0.0;
	for (int itr = 0; itr < corners.size(); itr++) {
		//printf("rgb %.3f %.3f %.3f ", corners.at(itr)[0], corners.at(itr)[1], corners.at(itr)[2]);
		rmin = corners.at(itr)[0] > rmin ? rmin : corners.at(itr)[0];
		rmax = corners.at(itr)[0] < rmax ? rmax : corners.at(itr)[0];
		gmin = corners.at(itr)[1] > gmin ? gmin : corners.at(itr)[1];
		gmax = corners.at(itr)[1] < gmax ? gmax : corners.at(itr)[1];
		bmin = corners.at(itr)[2] > bmin ? bmin : corners.at(itr)[2];
		bmax = corners.at(itr)[2] < bmax ? bmax : corners.at(itr)[2];
	}
	// if not terminated differenence is large, calculate the five points and go to the level four boxes
	if ((depth > 0) && (rmax - rmin > 0.1 || gmax - gmin > 0.1 || bmax - bmin > 0.1)) {
		vec3f center = trace(scene, (x1 + x2) / 2, (y1 + y2) / 2);
		vec3f centerdown = trace(scene, (x1 + x2) / 2, y1);
		vec3f centerup = trace(scene, (x1 + x2) / 2, y2);
		vec3f leftmiddle = trace(scene, x1, (y1 + y2) / 2);
		vec3f rightmiddle = trace(scene, x2, (y1 + y2) / 2);
		// Note ultimate variables are only accumulated when they were calculated
		*resultcol += center + centerdown + centerup + leftmiddle + rightmiddle;
		*total += 5;

		vector<vec3f> zuoxia{corners.at(0), centerdown, leftmiddle, center};
		adaptSquare(x1, y1, (x1+x2)/2, (y1+y2)/2, zuoxia, depth-1, total, resultcol);
		vector<vec3f> youxia{ centerdown, corners.at(1), center, rightmiddle};
		adaptSquare((x1+x2)/2, y1, x2, (y1 + y2) / 2, youxia, depth - 1, total, resultcol);
		vector<vec3f> zuoshang{ leftmiddle, center, corners.at(2), centerup};
		adaptSquare(x1, (y1+y2)/2, (x1 + x2) / 2, y2, zuoshang, depth - 1, total, resultcol);
		vector<vec3f> youshang{ center, rightmiddle, centerup, corners.at(3) };
		adaptSquare((x1+x2)/2, (y1+y2)/2, y1, y2, youshang, depth - 1, total, resultcol);
	}
	else {
		// else stop recursion and return the average pixels
		// nothing to do here
		return;
	}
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

void RayTracer::setWarnPointGamma(int g) {
	if (!m_bSceneLoaded) { return; }
	scene->setWarnPointGamma(g);
}


void RayTracer::setAdaptiveSuper(bool val) { adaptiveSuper = val; }
void RayTracer::setSuperSample(bool val) { superSample = val; }
void RayTracer::setJitter(bool val) { jitter = val; }
void RayTracer::setAntialiasingSamples(int val) { samples = val; }

vector<vec3f> RayTracer::antialiasPoints(int iint, int jint, int width, int height) {
	vector<vec3f> sampledPoints{};
	double i = double(iint);
	double j = double(jint);
	double w = double(width);
	double h = double(height);
	if (!superSample && !adaptiveSuper) {
		vec3f point(i/w, j/h, 0);
		sampledPoints.push_back(point);
	}
	else if (superSample && !jitter){
		// equal spacing super sub-pixel sampling, fixed grid world
		for (int x = 0; x < samples; x++) {
			for (int y = 0; y < samples; y++) {
				vec3f point = vec3f(i / w + 1 / w * double(x) / double(samples), j / h + 1 / h * double(y) / double(samples), 0);
				sampledPoints.push_back(point);
			}
		}
	}
	else if (superSample && jitter){
		// jitter = uniform sampling displaced by a fraction of the size of the subpixel distance
		double subx = 1 / w / double(samples);
		double suby = 1 / h / double(samples);
		double xcoord, ycoord;
		for (int x = 0; x < samples; x++) {
			for (int y = 0; y < samples; y++) {
				xcoord = i / w + 1 / w * double(x) / double(samples) + ((double)rand() / RAND_MAX)*subx;
				ycoord = j / h + 1 / h * double(y) / double(samples) + ((double)rand() / RAND_MAX) * suby;
				sampledPoints.push_back(vec3f(xcoord, ycoord, 0));
			}
		}
	}
	else {
		// adaptive samples: first level do the four corners of the pixel, adaptive subdivision determined upon the value
		sampledPoints.push_back(vec3f(i / w, j / h, 0));
		sampledPoints.push_back(vec3f((i+1) / w, j / h, 0));
		sampledPoints.push_back(vec3f(i / w, (j+1) / h, 0));
		sampledPoints.push_back(vec3f((i+1) / w, (j+1) / h, 0));
	}
	return sampledPoints;
}