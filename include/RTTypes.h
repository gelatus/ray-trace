// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTTypes.h
// Purpose : Declarations of primitive geometry types used in the ray tracer 
//           application.
//
// Author  : Mario Garcia
// Date    : May 1996
// =============================================================================

#ifndef _H_RT_TYPES
#define _H_RT_TYPES

#include <list>
#include <iostream>

// ========================
//       CONSTANTS 
// ========================

enum RTBoolean { kFalse, kTrue };

enum RTStatus  { kFailure, kSuccess };

enum RTObjectType {
	kNull,
	kPolygon,
	kSphere
};

// ========================
//       DATA TYPES 
// ========================

// ================================ RTColorRGB ===============================

struct RTColorRGB {
	float r;
	float g;
	float b;

	// Constructors	
	RTColorRGB() { r = g = b = 0.0; }
	RTColorRGB(float rc, float gc, float bc) {
		r = rc;
		g = gc;
		b = bc;
	}
	
	// Modifiers
	void set(float rc, float gc, float bc) {
		r = rc;
		g = gc;
		b = bc;
	}
	
	void normalize() {
		float maxVal = 0.0;
		
		if ( r > maxVal ) maxVal = r;
		if ( g > maxVal ) maxVal = g;
		if ( b > maxVal ) maxVal = b;
		
		if ( maxVal > 1. ) {
			r /= maxVal;
			g /= maxVal;
			b /= maxVal;
		} 		
	}

	friend std::istream& operator>>(std::istream&, RTColorRGB&);	
};


// ================================= RTPoint =================================

struct RTPoint2D {
	float x;
	float y;
};

struct RTPoint3D {
	float x;
	float y;
	float z;
	
	RTPoint3D() { x = y = z = 0.0; }

	void set(float xc, float yc, float zc) {
		x = xc;
		y = yc;
		z = zc;
	}

	friend std::istream& operator>>(std::istream& in, RTPoint3D& point);
};


// ================================ RTVector =================================

struct RTVector2D {
	float x;
	float y;
};

struct RTVector3D {
	float x;
	float y;
	float z;

	RTVector3D() { x = y = z = 0.0; }
	void set(float xc, float yc, float zc) {
		x = xc;
		y = yc;
		z = zc;
	}

	friend std::istream& operator>>(std::istream& in, RTVector3D& vec);
};


// ================================ RTRay3D ===================================

struct RTRay3D {
	RTPoint3D   origin;
	RTVector3D  direction;
};

// ============================ RTPlaneEquation ===============================

struct RTPlaneEquation {
	RTVector3D normal;
	float    constant;
};


// ============================= RTPointLight ==================================

struct RTPointLight {
	RTPoint3D  location;
	RTColorRGB color;

	friend std::istream& operator>>(std::istream& in, RTPointLight& lt);
};

typedef std::list<RTPointLight*> RTLightList;

// =============================== RTCamera ====================================

struct RTCamera {
	RTPoint3D    eye;
	RTVector3D   up;
	RTVector3D   lookAt;
	float        dist;
	float        width, height;
	int          pixelsWidth, pixelsHeight;
	
	friend std::istream& operator>>(std::istream& in, RTCamera& camera);
};

// ============================= RTIntersection =================================

class RTObject;

struct RTIntersection {
	RTPoint3D p;      // point of intersection
	RTObject *obj;    // object we hit
	RTBoolean enter;  // entering or leaving object
	float     krefr;  // index of refraction of material we're in when < t
};


#endif
