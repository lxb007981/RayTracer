#include "ray.h"
#include "material.h"
#include "light.h"
#include "../ui/TraceUI.h"


// Apply the phong model to this point on the surface of the object, returning
// the color of that point.
extern TraceUI* traceUI;

vec3f Material::shade( Scene *scene, const ray& r, const isect& i, bool softShadow) const
{
	// YOUR CODE HERE

	// For now, this method just returns the diffuse color of the object.
	// This gives a single matte color for every distinct surface in the
	// scene, and that's it.  Simple, but enough to get you started.
	// (It's also inconsistent with the phong model...)

	// Your mission is to fill in this method with the rest of the phong
	// shading model, including the contributions of all the light sources.
    // You will need to call both distanceAttenuation() and shadowAttenuation()
    // somewhere in your code in order to compute shadows and light falloff.
	vec3f color = ke;
	
	vec3f one = vec3f(1, 1, 1);
	vec3f opacity = one - kt;

	// verified that material is loaded correctly.
	//printf("kd [%.3f %.3f %.3f] ks [%.3f %.3f %.3f] shine %.3f\n", kd[0], kd[1], kd[2], ks[0], ks[1], ks[2], shininess);

	color += prod(opacity, prod(ka, scene->getAmbientLight()));

	vec3f N = i.N;
	vec3f P = r.at(i.t);
	vec3f V = -r.getDirection();
	Light* pLight;
	vec3f intensity;
	for (auto iter = scene->beginLights(); iter != scene->endLights(); ++iter)
	{
		pLight = *iter;
		intensity = pLight->getColor(P);
		double softShadowFactor = 1;
		// soft shadow only applicable to Point Light Source
		if (softShadow && (pLight->getName() == 'P')) {
			int numberRays = 20;
			int hit = 0;
			vec3f pointLight = dynamic_cast<PointLight*>(pLight)->getPosition();
			double distance = (P - pointLight).length();
			for (int i = 0; i < numberRays; i++) {
				vec3f point = samplePointsAround(pointLight, N, (pointLight - P).normalize(), distance / 6);
				isect intersect;
				bool doesIntersect = scene->intersect(ray(P, (point - P).normalize()), intersect);
				if (!doesIntersect || distance - intersect.t <= RAY_EPSILON) 
				{ 
					hit += 1; 
				}
			}
			softShadowFactor = double(hit) / double(numberRays);
			//printf("distance %.3f total hits %d, light %.3f %.3f %.3f \n",distance, hit, pointLight[0], pointLight[1], pointLight[2]);
		}

		vec3f L = pLight->getDirection(P).normalize();	// point to light source
		double distAtte = pLight->distanceAttenuation(P);
		vec3f shadowAtte;
		if (softShadow && (pLight->getName() == 'P')) { 
			shadowAtte = intensity * softShadowFactor;
		}
		else { 
			shadowAtte = pLight->shadowAttenuation(P); 
		}
		vec3f attenuation = distAtte * shadowAtte;
		vec3f diffuseTerm;
		if (traceUI->getEnableTexture() && traceUI->textureLoaded()) {
			diffuseTerm = prod(i.textureColor * max(L.dot(N), 0.0), opacity);
		}
		else if (traceUI->getEnableSolidTexture()) {
			diffuseTerm = prod(i.textureColor * max(L.dot(N), 0.0), opacity);
		}
		else{
			diffuseTerm = prod(kd * max(L.dot(N), 0.0), opacity);
		}
		vec3f R = 2 * L.dot(N) * N - L;
		R = R.normalize();
		vec3f specularTerm = ks * (pow(max(0.0, R.dot(V)), shininess * 128));
		color += prod(attenuation, diffuseTerm + specularTerm);
	}

	return color;
}
