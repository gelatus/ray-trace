// ==============================================================================
// Project :
// File    : RTSphere.h
// Purpose :
//
// Author  : Mario Garcia
// Date    :   
// =============================================================================

#ifndef _H_RT_SPHERE
#define _H_RT_SPHERE

#include "RTObject.h"

// ================================== RTSphere =====================================

class RTSphere : public RTObject {
private:

	RTPoint3D _center;
	float     _radius;

public:
	
	friend std::istream& operator>>(std::istream& in, RTSphere& sphere);

	// Constructors
	
	RTSphere() : RTObject(kSphere) {
		_center.x = 0.;
		_center.y = 0.;
		_center.z = 0.;
		_radius = 1.0;
	}
	
	RTSphere(const RTPoint3D& center, float radius) : RTObject(kSphere) {
		_center = center;
		_radius = radius;
	}
	
	// Destructor
	
	~RTSphere() { }
	
	// Modifiers
	void setCenter(float x, float y, float z) {
		_center.x = x;
		_center.y = y;
		_center.z = z;
	}
	
	void setRadius(float r) { _radius = r; }
	
	// Accessors
	const RTPoint3D& center() const { return _center; }
	float            radius() const { return _radius; }
	
	// Methods

	virtual RTBoolean rayIntersect(const RTRay3D& ray, RTIntersection& isect);
	                                  
	virtual void      getNormal(const RTPoint3D& p, RTVector3D& nVector);
};


#endif
