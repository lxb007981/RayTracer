//
// TraceUI.h
//
// Handles FLTK integration and other user interface tasks
//
#include <stdio.h>
#include <time.h>
#include <string.h>

#include <FL/fl_ask.h>

#include "TraceUI.h"
#include "../RayTracer.h"
#include "../fileio/bitmap.h"

static bool done;

//------------------------------------- Help Functions --------------------------------------------
TraceUI* TraceUI::whoami(Fl_Menu_* o)	// from menu item back to UI itself
{
	return ( (TraceUI*)(o->parent()->user_data()) );
}

//--------------------------------- Callback Functions --------------------------------------------
void TraceUI::cb_load_scene(Fl_Menu_* o, void* v) 
{
	TraceUI* pUI=whoami(o);
	
	char* newfile = fl_file_chooser("Open Scene?", "*.ray", NULL );

	if (newfile != NULL) {
		char buf[256];

		if (pUI->raytracer->loadScene(newfile)) {
			sprintf(buf, "Ray <%s>", newfile);
			done=true;	// terminate the previous rendering
		} else{
			sprintf(buf, "Ray <Not Loaded>");
		}

		pUI->m_mainWindow->label(buf);
	}
}

void TraceUI::cb_load_background(Fl_Menu_* o, void* v)
{
	TraceUI* pUI = whoami(o);

	char* newfile = fl_file_chooser("Open Image?", "*.bmp", NULL);
	if (newfile != NULL)
	{
		if (pUI->raytracer->loadBackground(newfile))
		{
			pUI->m_EnableBackgroundButton->activate();
		}
	}
}

void TraceUI::cb_enable_background(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_bEnableBackground = bool(((Fl_Check_Button*)o)->value());
}

void TraceUI::cb_enable_bump_map(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_bEnableBumpMap = !pUI->m_bEnableTexture;
}

void TraceUI::cb_load_texture(Fl_Menu_* o, void* v)
{
	TraceUI* pUI = whoami(o);
	char* newfile = fl_file_chooser("Open Image?", "*.bmp", NULL);
	if (newfile != NULL)
	{
		if (pUI->raytracer->loadTexture(newfile))
		{
			pUI->m_bTextureLoaded = true;
		}
	}
}

void TraceUI::cb_load_normal(Fl_Menu_* o, void* v)
{
	TraceUI* pUI = whoami(o);
	if (!pUI->m_bTextureLoaded) {
		fl_alert("Load a texture image first!");
		return;
	}
	char* newfile = fl_file_chooser("Open Image?", "*.bmp", NULL);
	if (newfile != NULL)
	{
		pUI->m_bNormalLoaded = pUI->raytracer->loadNormal(newfile);
	}
}


void TraceUI::cb_enable_texture(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_bEnableTexture = !pUI->m_bEnableTexture;
}

void TraceUI::cb_enable_solid_texture(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_bEnableSolidTexture = !pUI->m_bEnableSolidTexture;;
}

void TraceUI::cb_change_solid_texture(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->solidTextureColorOrWood = !pUI->solidTextureColorOrWood;
}


void TraceUI::cb_enable_fresnel(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_bFresnelEnabled = !pUI->m_bFresnelEnabled;
}



void TraceUI::cb_save_image(Fl_Menu_* o, void* v) 
{
	TraceUI* pUI=whoami(o);
	
	char* savefile = fl_file_chooser("Save Image?", "*.bmp", "save.bmp" );
	if (savefile != NULL) {
		pUI->m_traceGlWindow->saveImage(savefile);
	}
}

void TraceUI::cb_exit(Fl_Menu_* o, void* v)
{
	TraceUI* pUI=whoami(o);

	// terminate the rendering
	done=true;

	pUI->m_traceGlWindow->hide();
	pUI->m_mainWindow->hide();
}

void TraceUI::cb_exit2(Fl_Widget* o, void* v) 
{
	TraceUI* pUI=(TraceUI *)(o->user_data());
	
	// terminate the rendering
	done=true;

	pUI->m_traceGlWindow->hide();
	pUI->m_mainWindow->hide();
}

void TraceUI::cb_about(Fl_Menu_* o, void* v) 
{
	fl_message("RayTracer Project, FLTK version for CS 341 Spring 2002. Latest modifications by Jeff Maurer, jmaurer@cs.washington.edu");
}

void TraceUI::cb_sizeSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI=(TraceUI*)(o->user_data());
	
	pUI->m_nSize=int( ((Fl_Slider *)o)->value() ) ;
	int	height = (int)(pUI->m_nSize / pUI->raytracer->aspectRatio() + 0.5);
	pUI->m_traceGlWindow->resizeWindow( pUI->m_nSize, height );
}

void TraceUI::cb_depthSlides(Fl_Widget* o, void* v)
{
	((TraceUI*)(o->user_data()))->m_nDepth=int( ((Fl_Slider *)o)->value() ) ;
}

void TraceUI::cb_thresSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->m_dThreshold = int(((Fl_Slider*)o)->value());
}

void TraceUI::cb_constantAttenuationCoeffSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->constantAttenuationCoeff = float(((Fl_Slider*)o)->value());
	pUI->raytracer->setDistAtteCoeff(pUI->constantAttenuationCoeff, pUI->linearAttenuationCoeff, pUI->quadraticAttenuationCoeff);
}

void TraceUI::cb_linearAttenuationCoeffSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->linearAttenuationCoeff = float(((Fl_Slider*)o)->value());
	pUI->raytracer->setDistAtteCoeff(pUI->constantAttenuationCoeff, pUI->linearAttenuationCoeff, pUI->quadraticAttenuationCoeff);
}

void TraceUI::cb_quadraticAttenuationCoeffSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->quadraticAttenuationCoeff = float(((Fl_Slider*)o)->value());
	pUI->raytracer->setDistAtteCoeff(pUI->constantAttenuationCoeff, pUI->linearAttenuationCoeff, pUI->quadraticAttenuationCoeff);
}

void TraceUI::cb_ambientCoeffSlides(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->ambientCoeff = float(((Fl_Slider*)o)->value());
	pUI->raytracer->setAmbientCoeff(pUI->ambientCoeff);
}

void TraceUI::cb_scalelightDistance(Fl_Widget* o, void* v) {
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->lightDistance = float(((Fl_Slider*)o)->value());
	pUI->raytracer->setLightDistance(pUI->lightDistance);
}

//---Anti-aliasing buttons
void TraceUI::cb_superSample(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->superSample) { 
		pUI->superSample = FALSE; 
		pUI->adaptiveSuper = FALSE;
		pUI->m_adaptiveSuperLightButton->activate();
	}
	else { 
		pUI->superSample = TRUE;
		pUI->adaptiveSuper = FALSE;
		// deselect the adaptive Super
		pUI->m_adaptiveSuperLightButton->deactivate();
	}
	pUI->raytracer->setAdaptiveSuper(pUI->adaptiveSuper);
	pUI->raytracer->setSuperSample(pUI->superSample);
}

void TraceUI::cb_adaptiveSuper(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->adaptiveSuper) {
		pUI->adaptiveSuper = FALSE;
		pUI->superSample = FALSE;
		pUI->m_superSampleLightButton->activate();
	}
	else {
		pUI->adaptiveSuper = TRUE;
		pUI->superSample = FALSE;
		// deselect the super sample button
		pUI->m_superSampleLightButton->deactivate();
	}
	pUI->raytracer->setAdaptiveSuper(pUI->adaptiveSuper);
	pUI->raytracer->setSuperSample(pUI->superSample);
}

void TraceUI::cb_jitter(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->jitter) pUI->jitter = FALSE;
	else pUI->jitter = TRUE;
	pUI->raytracer->setJitter(pUI->jitter);
}

void TraceUI::cb_antialiasingSamples(Fl_Widget* o, void* v) {
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->samples = int(((Fl_Slider*)o)->value());
	pUI->raytracer->setAntialiasingSamples(pUI->samples);
}

void TraceUI::cb_warnPointGamma(Fl_Widget* o, void* v) {
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->gamma = int(((Fl_Slider*)o)->value());
	pUI->raytracer->setWarnPointGamma(pUI->gamma);
}

void TraceUI::cb_softShadow(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->softShadow) pUI->softShadow = FALSE;
	else pUI->softShadow = TRUE;
	pUI->raytracer->setSoftShadow(pUI->softShadow);
}

void TraceUI::cb_motionBlur(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->motionBlur) pUI-> motionBlur = FALSE;
	else pUI->motionBlur = TRUE;
	pUI->raytracer->setMotionBlur(pUI->motionBlur);
}

void TraceUI::cb_load_height(Fl_Menu_* o, void* v)
{
	TraceUI* pUI = whoami(o);

	char* newfile = fl_file_chooser("Open Height Map?", "*.bmp", NULL);

	if (newfile != NULL) {
		char buf[256];

		if (pUI->raytracer->loadHeightMap(newfile)) {
			sprintf(buf, "Height Map <%s>", newfile);
			done = true;	// terminate the previous rendering
		}
		else {
			sprintf(buf, "Height Map <Not Loaded>");
		}
		pUI->m_mainWindow->label(buf);
	}
}

void TraceUI::cb_glossyReflection(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->glossyReflection) pUI->glossyReflection = FALSE;
	else pUI->glossyReflection = TRUE;
	pUI->raytracer->setGlossyReflection(pUI->glossyReflection);
}

void TraceUI::cb_depthOfField(Fl_Widget* o, void* v)
{
	TraceUI* pUI = (TraceUI*)(o->user_data());
	if (pUI->depthOfField) pUI->depthOfField = FALSE;
	else pUI->depthOfField = TRUE;
	pUI->raytracer->setDepthOfField(pUI->depthOfField);
}

void TraceUI::cb_focalLength(Fl_Widget* o, void* v) {
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->focalLength = double(((Fl_Slider*)o)->value());
	pUI->raytracer->setFocalLength(pUI->focalLength);
}

void TraceUI::cb_apertureSize(Fl_Widget* o, void* v) {
	TraceUI* pUI = (TraceUI*)(o->user_data());
	pUI->apertureSize = int(((Fl_Slider*)o)->value());
	pUI->raytracer->setApertureSize(pUI->apertureSize);
}

void TraceUI::cb_render(Fl_Widget* o, void* v)
{
	char buffer[256];

	TraceUI* pUI=((TraceUI*)(o->user_data()));
	
	if (pUI->raytracer->sceneLoaded()) {
		int width=pUI->getSize();
		int	height = (int)(width / pUI->raytracer->aspectRatio() + 0.5);
		pUI->m_traceGlWindow->resizeWindow( width, height );

		pUI->m_traceGlWindow->show();

		pUI->raytracer->traceSetup(width, height);
		
		// Save the window label
		const char *old_label = pUI->m_traceGlWindow->label();

		// start to render here	
		done=false;
		clock_t prev, now;
		prev=clock();
		
		pUI->m_traceGlWindow->refresh();
		Fl::check();
		Fl::flush();

		for (int y=0; y<height; y++) {
			for (int x=0; x<width; x++) {
				if (done) break;
				
				// current time
				now = clock();

				// check event every 1/2 second
				if (((double)(now-prev)/CLOCKS_PER_SEC)>0.5) {
					prev=now;

					if (Fl::ready()) {
						// refresh
						pUI->m_traceGlWindow->refresh();
						// check event
						Fl::check();

						if (Fl::damage()) {
							Fl::flush();
						}
					}
				}

				pUI->raytracer->tracePixel( x, y );
		
			}
			if (done) break;

			// flush when finish a row
			if (Fl::ready()) {
				// refresh
				pUI->m_traceGlWindow->refresh();

				if (Fl::damage()) {
					Fl::flush();
				}
			}
			// update the window label
			sprintf(buffer, "(%d%%) %s", (int)((double)y / (double)height * 100.0), old_label);
			pUI->m_traceGlWindow->label(buffer);
			
		}
		done=true;
		pUI->m_traceGlWindow->refresh();

		// Restore the window label
		pUI->m_traceGlWindow->label(old_label);		
	}
}

void TraceUI::cb_stop(Fl_Widget* o, void* v)
{
	done=true;
}

void TraceUI::show()
{
	m_mainWindow->show();
}

void TraceUI::setRayTracer(RayTracer *tracer)
{
	raytracer = tracer;
	m_traceGlWindow->setRayTracer(tracer);
}

int TraceUI::getSize()
{
	return m_nSize;
}

int TraceUI::getDepth()
{
	return m_nDepth;
}

double TraceUI::getThreshold()
{
	return m_dThreshold;
}

bool TraceUI::getEnableBackground()
{
	return m_bEnableBackground;
}

bool TraceUI::getEnableTexture()
{
	return m_bEnableTexture;
}

bool TraceUI::getEnableSolidTexture()
{
	return m_bEnableSolidTexture;
}

bool TraceUI::getEnableBumpMap()
{
	return m_bEnableBumpMap;
}

bool TraceUI::getEnableFresnel()
{
	return m_bFresnelEnabled;
}

bool TraceUI::textureLoaded()
{
	return m_bTextureLoaded;
}

void TraceUI::loadTextureExternal(const char* newfile)
{
	if (newfile != NULL)
	{
		if (raytracer->loadTexture(newfile))
		{
			m_bTextureLoaded = true;
		}
	}
}

bool TraceUI::normalLoaded()
{
	return m_bNormalLoaded;
}


vec3f TraceUI::getTexturePixel(double x, double y)
{
	return raytracer->getTexturePixel(x, y);
}

vec3f TraceUI::getSolidTexturePixel(vec3f position, bool woodOrColorboard)
{
	return raytracer->getSolidTexturePixel(position, woodOrColorboard);
}

// menu definition
Fl_Menu_Item TraceUI::menuitems[] = {
	{ "&File",		0, 0, 0, FL_SUBMENU },
		{ "&Load Scene...",			FL_ALT + 'l', (Fl_Callback *)TraceUI::cb_load_scene },
		{ "&Load Background",		FL_ALT + 'b', (Fl_Callback *)TraceUI::cb_load_background },
		{ "&Load Texture Image",	FL_ALT + 't', (Fl_Callback*)TraceUI::cb_load_texture },
		{ "&Load Normal",			FL_ALT + 'n', (Fl_Callback*)TraceUI::cb_load_normal },
		{ "&Load HField Map",		FL_ALT + 'h', (Fl_Callback*)TraceUI::cb_load_height },
		{ "&Save Image...",			FL_ALT + 's', (Fl_Callback *)TraceUI::cb_save_image },
		{ "&Exit",					FL_ALT + 'e', (Fl_Callback *)TraceUI::cb_exit },
		{ 0 },

	{ "&Help",		0, 0, 0, FL_SUBMENU },
		{ "&About",	FL_ALT + 'a', (Fl_Callback *)TraceUI::cb_about },
		{ 0 },

	{ 0 }
};


TraceUI::TraceUI() {
	// init.
	m_nDepth = 0;
	m_nSize = 150;
	m_dThreshold = 0.00;
	constantAttenuationCoeff = 0.25;
	linearAttenuationCoeff = 0.25;
	quadraticAttenuationCoeff = 0.5;
	ambientCoeff = 1.0;
	lightDistance = 1.0;
	m_bEnableBackground = false;
	m_bEnableBumpMap = false;
	m_bEnableTexture = false;
	m_bTextureLoaded = false;
	m_bEnableSolidTexture = false;
	solidTextureColorOrWood = false;
	m_bNormalLoaded = false;
	m_bFresnelEnabled = false;
	superSample = FALSE;
	adaptiveSuper = FALSE;
	jitter = FALSE;
	samples = 1;
	gamma = 1;

	softShadow = FALSE;
	motionBlur = FALSE;
	glossyReflection = FALSE;
	depthOfField = FALSE;
	focalLength = 1.0;
	apertureSize = 1;


	m_mainWindow = new Fl_Window(100, 40, 400, 700, "Ray <Not Loaded>");
	m_mainWindow->user_data((void*)(this));	// record self to be used by static callback functions
	// install menu bar
	m_menubar = new Fl_Menu_Bar(0, 0, 400, 25);
	m_menubar->menu(menuitems);

	// install slider depth
	m_depthSlider = new Fl_Value_Slider(10, 30, 180, 20, "Depth");
	m_depthSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_depthSlider->type(FL_HOR_NICE_SLIDER);
	m_depthSlider->labelfont(FL_COURIER);
	m_depthSlider->labelsize(12);
	m_depthSlider->minimum(0);
	m_depthSlider->maximum(10);
	m_depthSlider->step(1);
	m_depthSlider->value(m_nDepth);
	m_depthSlider->align(FL_ALIGN_RIGHT);
	m_depthSlider->callback(cb_depthSlides);

	// install slider size
	m_sizeSlider = new Fl_Value_Slider(10, 55, 180, 20, "Size");
	m_sizeSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_sizeSlider->type(FL_HOR_NICE_SLIDER);
    m_sizeSlider->labelfont(FL_COURIER);
    m_sizeSlider->labelsize(12);
	m_sizeSlider->minimum(64);
	m_sizeSlider->maximum(512);
	m_sizeSlider->step(1);
	m_sizeSlider->value(m_nSize);
	m_sizeSlider->align(FL_ALIGN_RIGHT);
	m_sizeSlider->callback(cb_sizeSlides);

	// install slider constant attenuation
	m_constantAttenuationSlider = new Fl_Value_Slider(10, 80, 180, 20, "Attenuation, Constant");
	m_constantAttenuationSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_constantAttenuationSlider->type(FL_HOR_NICE_SLIDER);
	m_constantAttenuationSlider->labelfont(FL_COURIER);
	m_constantAttenuationSlider->labelsize(12);
	m_constantAttenuationSlider->minimum(0.0);
	m_constantAttenuationSlider->maximum(1.0);
	m_constantAttenuationSlider->step(0.01);
	m_constantAttenuationSlider->value(constantAttenuationCoeff);
	m_constantAttenuationSlider->align(FL_ALIGN_RIGHT);
	m_constantAttenuationSlider->callback(cb_constantAttenuationCoeffSlides);

	// install slider linear attenuation
	m_linearAttenuationSlider = new Fl_Value_Slider(10, 105, 180, 20, "Attenuation, Linear");
	m_linearAttenuationSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_linearAttenuationSlider->type(FL_HOR_NICE_SLIDER);
	m_linearAttenuationSlider->labelfont(FL_COURIER);
	m_linearAttenuationSlider->labelsize(12);
	m_linearAttenuationSlider->minimum(0.0);
	m_linearAttenuationSlider->maximum(1.0);
	m_linearAttenuationSlider->step(0.01);
	m_linearAttenuationSlider->value(linearAttenuationCoeff);
	m_linearAttenuationSlider->align(FL_ALIGN_RIGHT);
	m_linearAttenuationSlider->callback(cb_linearAttenuationCoeffSlides);

	// install slider quadratic attenuation
	m_quadraticAttenuationSlider = new Fl_Value_Slider(10, 130, 180, 20, "Attenuation, Quadratic");
	m_quadraticAttenuationSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_quadraticAttenuationSlider->type(FL_HOR_NICE_SLIDER);
	m_quadraticAttenuationSlider->labelfont(FL_COURIER);
	m_quadraticAttenuationSlider->labelsize(12);
	m_quadraticAttenuationSlider->minimum(0.0);
	m_quadraticAttenuationSlider->maximum(1.0);
	m_quadraticAttenuationSlider->step(0.01);
	m_quadraticAttenuationSlider->value(quadraticAttenuationCoeff);
	m_quadraticAttenuationSlider->align(FL_ALIGN_RIGHT);
	m_quadraticAttenuationSlider->callback(cb_quadraticAttenuationCoeffSlides);

	// install slider ambient coeff
	m_ambientSlider = new Fl_Value_Slider(10, 155, 180, 20, "Ambient Scale");
	m_ambientSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_ambientSlider->type(FL_HOR_NICE_SLIDER);
	m_ambientSlider->labelfont(FL_COURIER);
	m_ambientSlider->labelsize(12);
	m_ambientSlider->minimum(0.0);
	m_ambientSlider->maximum(1.0);
	m_ambientSlider->step(0.01);
	m_ambientSlider->value(ambientCoeff);
	m_ambientSlider->align(FL_ALIGN_RIGHT);
	m_ambientSlider->callback(cb_ambientCoeffSlides);

	// install slider light scale
	m_lightDistanceScaleSlider = new Fl_Value_Slider(10, 180, 180, 20, "Light Distance Scale");
	m_lightDistanceScaleSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_lightDistanceScaleSlider->type(FL_HOR_NICE_SLIDER);
	m_lightDistanceScaleSlider->labelfont(FL_COURIER);
	m_lightDistanceScaleSlider->labelsize(12);
	m_lightDistanceScaleSlider->minimum(0.0);
	m_lightDistanceScaleSlider->maximum(1.0);
	m_lightDistanceScaleSlider->step(0.01);
	m_lightDistanceScaleSlider->value(lightDistance);
	m_lightDistanceScaleSlider->align(FL_ALIGN_RIGHT);
	m_lightDistanceScaleSlider->callback(cb_scalelightDistance);

	// install slider threshold
	m_thresSlider = new Fl_Value_Slider(10, 205, 180, 20, "Threshold");
	m_thresSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_thresSlider->type(FL_HOR_NICE_SLIDER);
	m_thresSlider->labelfont(FL_COURIER);
	m_thresSlider->labelsize(12);
	m_thresSlider->minimum(0.00);
	m_thresSlider->maximum(1.00);
	m_thresSlider->step(0.01);
	m_thresSlider->value(m_dThreshold);
	m_thresSlider->align(FL_ALIGN_RIGHT);
	m_thresSlider->callback(cb_thresSlides);


	m_EnableBackgroundButton = new Fl_Check_Button(10, 230, 117, 25, "&Background");
	m_EnableBackgroundButton->value(m_bEnableBackground);
	m_EnableBackgroundButton->user_data((void*)(this));
	m_EnableBackgroundButton->callback(cb_enable_background);
	m_EnableBackgroundButton->deactivate();

	// install antialiasing gadets
	m_superSampleLightButton = new Fl_Light_Button(10, 255, 110, 25, "Super Sample");
	m_superSampleLightButton->user_data((void*)(this));
	m_superSampleLightButton->labelfont(FL_COURIER);
	m_superSampleLightButton->labelsize(12);
	m_superSampleLightButton->callback(cb_superSample);

	m_adaptiveSuperLightButton = new Fl_Light_Button(130, 255, 110, 25, "Adapt Super");
	m_adaptiveSuperLightButton->user_data((void*)(this));
	m_adaptiveSuperLightButton->labelfont(FL_COURIER);
	m_adaptiveSuperLightButton->labelsize(12);
	m_adaptiveSuperLightButton->callback(cb_adaptiveSuper);

	m_jitterLightButton = new Fl_Light_Button(250, 255, 60, 25, "Jitter");
	m_jitterLightButton->user_data((void*)(this));
	m_jitterLightButton->labelfont(FL_COURIER);
	m_jitterLightButton->labelsize(12);
	m_jitterLightButton->callback(cb_jitter);

	// install slider antialising samples
	m_antialiasingSamplesSlider = new Fl_Value_Slider(10, 280, 180, 20, "Number of sup-pixel");
	m_antialiasingSamplesSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_antialiasingSamplesSlider->type(FL_HOR_NICE_SLIDER);
	m_antialiasingSamplesSlider->labelfont(FL_COURIER);
	m_antialiasingSamplesSlider->labelsize(12);
	m_antialiasingSamplesSlider->minimum(1);
	m_antialiasingSamplesSlider->maximum(5);
	m_antialiasingSamplesSlider->step(1);
	m_antialiasingSamplesSlider->value(samples);
	m_antialiasingSamplesSlider->align(FL_ALIGN_RIGHT);
	m_antialiasingSamplesSlider->callback(cb_antialiasingSamples);
	
	// install slider warn point gamma sliider
	m_warnPointGammaSlider = new Fl_Value_Slider(10, 305, 180, 20, "Warn Point Light Gamma");
	m_warnPointGammaSlider -> user_data((void*)(this));	// record self to be used by static callback functions
	m_warnPointGammaSlider -> type(FL_HOR_NICE_SLIDER);
	m_warnPointGammaSlider -> labelfont(FL_COURIER);
	m_warnPointGammaSlider -> labelsize(12);
	m_warnPointGammaSlider -> minimum(1);
	m_warnPointGammaSlider -> maximum(15);
	m_warnPointGammaSlider -> step(1);
	m_warnPointGammaSlider -> value(gamma);
	m_warnPointGammaSlider -> align(FL_ALIGN_RIGHT);
	m_warnPointGammaSlider -> callback(cb_warnPointGamma);


	// install supersampling gadets
	m_depthOfFieldButton =  new Fl_Light_Button(10, 330, 60, 25, "DOF");
	m_depthOfFieldButton -> user_data((void*)(this));
	m_depthOfFieldButton -> labelfont(FL_COURIER);
	m_depthOfFieldButton -> labelsize(12);
	m_depthOfFieldButton -> callback(cb_depthOfField);

	m_glossyReflectionButton = new Fl_Light_Button(80, 330, 80, 25, "Glossy");
	m_glossyReflectionButton->user_data((void*)(this));
	m_glossyReflectionButton->labelfont(FL_COURIER);
	m_glossyReflectionButton->labelsize(12);
	m_glossyReflectionButton->callback(cb_glossyReflection);

	m_softShadowButton = new Fl_Light_Button(170, 330, 100, 25, "Soft Shadow");
	m_softShadowButton->user_data((void*)(this));
	m_softShadowButton->labelfont(FL_COURIER);
	m_softShadowButton->labelsize(12);
	m_softShadowButton->callback(cb_softShadow);

	m_motionBlurButton = new Fl_Light_Button(280, 330, 60, 25, "Motion");
	m_motionBlurButton->user_data((void*)(this));
	m_motionBlurButton->labelfont(FL_COURIER);
	m_motionBlurButton->labelsize(12);
	m_motionBlurButton->callback(cb_motionBlur);

	m_bumpMappingButton = new Fl_Light_Button(100, 410, 110, 25, "Bump Mapping");
	m_bumpMappingButton->user_data((void*)(this));
	m_bumpMappingButton->labelfont(FL_COURIER);
	m_bumpMappingButton->labelsize(12);
	m_bumpMappingButton->callback(cb_enable_bump_map);

	m_textureButton = new Fl_Light_Button(10, 410, 80, 25, "Texture");
	m_textureButton->user_data((void*)(this));
	m_textureButton->labelfont(FL_COURIER);
	m_textureButton->labelsize(12);
	m_textureButton->callback(cb_enable_texture);

	m_fresnelButton = new Fl_Light_Button(220, 410, 80, 25, "Fresnel");
	m_fresnelButton->user_data((void*)(this));
	m_fresnelButton->labelfont(FL_COURIER);
	m_fresnelButton->labelsize(12);
	m_fresnelButton->callback(cb_enable_fresnel);

	m_solidTextureButton = new Fl_Light_Button(10, 440, 110, 25, "Solid Texture");
	m_solidTextureButton->user_data((void*)(this));
	m_solidTextureButton->labelfont(FL_COURIER);
	m_solidTextureButton->labelsize(12);
	m_solidTextureButton->callback(cb_enable_solid_texture);

	m_solidTextureTypeButton = new Fl_Light_Button(125, 440, 150, 25, "Wood VS ColorBoard");
	m_solidTextureTypeButton->user_data((void*)(this));
	m_solidTextureTypeButton->labelfont(FL_COURIER);
	m_solidTextureTypeButton->labelsize(12);
	m_solidTextureTypeButton->callback(cb_change_solid_texture);

	// install slider focal length aperture size	
	m_focalLengthSlider = new Fl_Value_Slider(10, 360, 180, 20, "Focal Length");
	m_focalLengthSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_focalLengthSlider->type(FL_HOR_NICE_SLIDER);
	m_focalLengthSlider->labelfont(FL_COURIER);
	m_focalLengthSlider->labelsize(12);
	m_focalLengthSlider->minimum(1);
	m_focalLengthSlider->maximum(5);
	m_focalLengthSlider->step(0.01);
	m_focalLengthSlider->value(focalLength);
	m_focalLengthSlider->align(FL_ALIGN_RIGHT);
	m_focalLengthSlider->callback(cb_focalLength);

	m_apertureSizeSlider = new Fl_Value_Slider(10, 385, 180, 20, "Aperture Size");
	m_apertureSizeSlider->user_data((void*)(this));	// record self to be used by static callback functions
	m_apertureSizeSlider->type(FL_HOR_NICE_SLIDER);
	m_apertureSizeSlider->labelfont(FL_COURIER);
	m_apertureSizeSlider->labelsize(12);
	m_apertureSizeSlider->minimum(1);
	m_apertureSizeSlider->maximum(5);
	m_apertureSizeSlider->step(1);
	m_apertureSizeSlider->value(apertureSize);
	m_apertureSizeSlider->align(FL_ALIGN_RIGHT);
	m_apertureSizeSlider->callback(cb_apertureSize);

	m_renderButton = new Fl_Button(240, 27, 70, 25, "&Render");
	m_renderButton->user_data((void*)(this));
	m_renderButton->callback(cb_render);

	m_stopButton = new Fl_Button(240, 55, 70, 25, "&Stop");
	m_stopButton->user_data((void*)(this));
	m_stopButton->callback(cb_stop);

	m_mainWindow->callback(cb_exit2);
	m_mainWindow->when(FL_HIDE);
    m_mainWindow->end();

	// image view
	m_traceGlWindow = new TraceGLWindow(100, 150, m_nSize, m_nSize, "Rendered Image");
	m_traceGlWindow->end();
	m_traceGlWindow->resizable(m_traceGlWindow);
}
