//
// rayUI.h
//
// The header file for the UI part
//

#ifndef __rayUI_h__
#define __rayUI_h__

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Value_Slider.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Button.H>

#include <FL/fl_file_chooser.H>		// FLTK file chooser

#include "TraceGLWindow.h"
#include "../vecmath/vecmath.h"

class TraceUI {
public:
	TraceUI();

	// The FLTK widgets
	Fl_Window*			m_mainWindow;
	Fl_Menu_Bar*		m_menubar;

	Fl_Slider*			m_sizeSlider;
	Fl_Slider*			m_depthSlider;
	Fl_Slider*			m_thresSlider;
	Fl_Slider*			m_constantAttenuationSlider;
	Fl_Slider*			m_linearAttenuationSlider;
	Fl_Slider*			m_quadraticAttenuationSlider;
	Fl_Slider*			m_ambientSlider;
	Fl_Slider*			m_lightDistanceScaleSlider;

	Fl_Light_Button*	m_superSampleLightButton;
	Fl_Light_Button*	m_adaptiveSuperLightButton;
	Fl_Light_Button*	m_jitterLightButton;
	Fl_Slider*			m_antialiasingSamplesSlider;
	Fl_Slider*			m_warnPointGammaSlider;

	Fl_Light_Button*    m_softShadowButton;
	Fl_Light_Button*	m_motionBlurButton;
	Fl_Light_Button*	m_glossyReflectionButton;
	Fl_Light_Button*	m_depthOfFieldButton;
	Fl_Light_Button*	m_textureButton;
	Fl_Light_Button*	m_solidTextureButton;
	Fl_Light_Button*	m_solidTextureTypeButton;
	Fl_Light_Button*	m_bumpMappingButton;
	Fl_Light_Button*	m_fresnelButton;

	Fl_Slider*			m_focalLengthSlider;
	Fl_Slider*			m_apertureSizeSlider;

	Fl_Button*			m_renderButton;
	Fl_Button*			m_stopButton;
	Fl_Check_Button*	m_EnableBackgroundButton;

	TraceGLWindow*		m_traceGlWindow;

	// member functions
	void show();

	void		setRayTracer(RayTracer *tracer);

	int			getSize();
	int			getDepth();
	double		getThreshold();
	bool		getEnableBackground();
	bool		getEnableTexture();
	bool		getEnableSolidTexture();
	bool		getEnableBumpMap();
	bool		getEnableFresnel();
	bool		textureLoaded();
	void		loadTextureExternal(const char* newfile);
	bool		normalLoaded();
	vec3f		getTexturePixel(double x, double y);
	vec3f		getSolidTexturePixel(vec3f position, bool woordOrColorBoard);
	bool        getSolidTextureType() { return solidTextureColorOrWood; }

private:
	RayTracer*	raytracer;

	int			m_nSize;
	int			m_nDepth;
	int			m_nTextureWidth;
	int			m_nTextureHeight;

	double		m_dThreshold;
	bool		m_bEnableBackground;
	bool		m_bEnableTexture;
	bool		m_bEnableSolidTexture;
	bool		m_bEnableBumpMap;
	bool		m_bTextureLoaded;
	bool		m_bNormalLoaded;
	bool		m_bFresnelEnabled;

	double		constantAttenuationCoeff;
	double		linearAttenuationCoeff;
	double		quadraticAttenuationCoeff;
	double      ambientCoeff;
	double		lightDistance;

	bool		solidTextureColorOrWood;
	bool		superSample;
	bool		adaptiveSuper;
	bool		jitter;
	int			samples;
	int			gamma;

	bool		softShadow;
	bool		motionBlur;
	bool        glossyReflection;
	bool        depthOfField;
	double		focalLength;
	int  		apertureSize;

// static class members
	static Fl_Menu_Item menuitems[];

	static TraceUI* whoami(Fl_Menu_* o);

	static void cb_load_scene(Fl_Menu_* o, void* v);
	static void cb_load_background(Fl_Menu_* o, void* v);
	static void cb_enable_background(Fl_Widget* o, void* v);
	static void cb_enable_bump_map(Fl_Widget* o, void* v);
	static void cb_enable_fresnel(Fl_Widget* o, void* v);
	static void cb_load_texture(Fl_Menu_* o, void* v);
	static void cb_enable_texture(Fl_Widget* o, void* v);
	static void cb_enable_solid_texture(Fl_Widget* o, void* v);
	static void cb_change_solid_texture(Fl_Widget* o, void* v);
	static void cb_load_normal(Fl_Menu_* o, void* v);
	static void cb_load_height(Fl_Menu_* o, void* v);
	static void cb_save_image(Fl_Menu_* o, void* v);
	static void cb_exit(Fl_Menu_* o, void* v);
	static void cb_about(Fl_Menu_* o, void* v);

	static void cb_exit2(Fl_Widget* o, void* v);

	static void cb_sizeSlides(Fl_Widget* o, void* v);
	static void cb_depthSlides(Fl_Widget* o, void* v);
	static void cb_thresSlides(Fl_Widget* o, void* v);

	static void cb_constantAttenuationCoeffSlides(Fl_Widget* o, void* v);
	static void cb_linearAttenuationCoeffSlides(Fl_Widget* o, void* v);
	static void cb_quadraticAttenuationCoeffSlides(Fl_Widget* o, void* v);
	static void cb_ambientCoeffSlides(Fl_Widget* o, void* v);
	static void cb_scalelightDistance(Fl_Widget* o, void* v);

	static void cb_superSample(Fl_Widget* o, void* v);
	static void cb_adaptiveSuper(Fl_Widget* o, void* v);
	static void cb_jitter(Fl_Widget* o, void* v);
	static void cb_antialiasingSamples(Fl_Widget* o, void* v);
	static void cb_warnPointGamma(Fl_Widget* o, void* v);

	static void cb_softShadow(Fl_Widget* o, void* v);
	static void cb_motionBlur(Fl_Widget* o, void* v);
	static void cb_glossyReflection(Fl_Widget* o, void* v);
	static void cb_depthOfField(Fl_Widget* o, void* v);
	static void cb_focalLength(Fl_Widget* o, void* v);
	static void cb_apertureSize(Fl_Widget* o, void* v);


	static void cb_render(Fl_Widget* o, void* v);
	static void cb_stop(Fl_Widget* o, void* v);
};

#endif
