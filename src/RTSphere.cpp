// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTSphere.cp
// Purpose : Implementation file for geometry objects used in ray tracer
//
// Author  : Mario Garcia
// Date    : May 1996
// =============================================================================

// =============================== INCLUDES ====================================

#include "RTSphere.h"
#include "RTMath.h"
#include <math.h>

// =============================== CONSTANTS ===================================

const float kTolerance = 1e-4;   // For 'zero' tests

// ================================ RTSphere ====================================


// ----------------------------------------------------------------------------
// RTSphere:: rayIntersect
// Compute the intersections between a ray and the sphere.
// ----------------------------------------------------------------------------
RTBoolean  RTSphere::rayIntersect( const RTRay3D& ray, RTIntersection& isect )
{
	float      t1, t2;     // parameters for ray equation
	float      b, disc;    // coefficients of the quadratic equation
	RTVector3D V;
	
	RTPoint3D_Subtract(center(), ray.origin, V);
	b = RTVector3D_Dot(V, ray.direction);
	disc = b*b - RTVector3D_Dot(V,V) + RT_Sqr(radius());
	if (disc < 0.)
		return kFalse;
		
	disc = sqrt(disc);
	t2 = b + disc;
	if ( t2 <= kTolerance )
		return kFalse;
		
	t1 = b - disc;
	
	if ( t1 > kTolerance )	{
		isect.p.x = ray.origin.x + t1*ray.direction.x;
		isect.p.y = ray.origin.y + t1*ray.direction.y;
		isect.p.z = ray.origin.z + t1*ray.direction.z;
		isect.obj = this;
		isect.enter = kTrue;
		isect.krefr = 1.0;
	} else { 
		isect.p.x = ray.origin.x + t2*ray.direction.x;
		isect.p.y = ray.origin.y + t2*ray.direction.y;
		isect.p.z = ray.origin.z + t2*ray.direction.z;
		isect.obj = this;
		isect.enter = kFalse;
		isect.krefr = this->refractionIndex();
	}
		
	return kTrue;
}


// ----------------------------------------------------------------------------
// RTSphere::getNormal
// Compute the surface normal of a plane tangential to the sphere at the point p. 
// This function assumes that the point p is in fact on the surface
// of the sphere. The resulting vector is returned unormalized.
// Ref: Foley et al, p. 703
// ----------------------------------------------------------------------------
void RTSphere::getNormal(const RTPoint3D& p, RTVector3D& nVector)
{
	RTPoint3D_Subtract(p, center(), nVector);
	RTVector3D_Normalize(nVector,nVector);
}


// ----------------------------------------------------------------------------
// operator<<
// Read sphere data from input stream
// ----------------------------------------------------------------------------
std::istream& operator>>(std::istream& in, RTSphere& sphere)
{
	in >> sphere._center;
	in >> sphere._radius;
	in >> sphere._ambientColor;
	in >> sphere._diffuseColor;
	in >> sphere._specularColor;
	in >> sphere._transmissionCoefficient;
	in >> sphere._refractionIndex;
	in >> sphere._shininess;
	return in;
}
