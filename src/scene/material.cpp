#include "ray.h"
#include "material.h"
#include "light.h"

// Apply the phong model to this point on the surface of the object, returning
// the color of that point.
vec3f Material::shade( Scene *scene, const ray& r, const isect& i ) const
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
	for (auto iter = scene->beginLights(); iter != scene->endLights(); ++iter)
	{
		pLight = *iter;
		vec3f L = pLight->getDirection(P).normalize();	// point to light source
		vec3f intensity = pLight->getColor(P);
		double distAtte = pLight->distanceAttenuation(P);
		vec3f shadowAtte = pLight->shadowAttenuation(P);
		vec3f attenuation = distAtte * shadowAtte;
		vec3f diffuseTerm = prod(prod(intensity, kd * max(L.dot(N), 0.0)), opacity);

		vec3f R = 2 * L.dot(N) * N - L;
		R = R.normalize();
		vec3f specularTerm = ks * (pow(max(0.0, R.dot(V)), shininess * 128));
		specularTerm = prod(specularTerm, intensity);

		color += prod(attenuation, diffuseTerm + specularTerm);
	}

	return color;
}
