// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTPolygon.h
// Purpose : Interface file for geometry objects used in ray tracer
//
// Author  : Mario Garcia
// Date    : May 1996  
// =============================================================================

#ifndef _H_RT_POLYGON
#define _H_RT_POLYGON

#include "RTObject.h"

// ================================ RTPolygon ==================================

class RTPolygon : public RTObject {
private:

	int     _dominantCoord;  // stores dominant coord for intersection tests
	int              _numVertices;
	RTPoint3D       *_vertices;
	RTPlaneEquation  _plane;

	RTStatus computePlaneEquation();

public:

	// Friends
	friend std::istream& operator>>(std::istream& in, RTPolygon& poly);

	// Constructors
	RTPolygon() : RTObject(kPolygon) {
		_numVertices = 0;
		_vertices = 0;
	}
	
	// Destructor
	~RTPolygon() { delete[] _vertices; }
	
	// Accessors
	int             numVertices() const      { return _numVertices; }
	RTPoint3D       *vertices()              { return _vertices; }
	const RTPoint3D &operator[](int i) const { return _vertices[i]; }
	
	// Algorithms
	virtual RTBoolean  rayIntersect( const RTRay3D& ray, 
	                                 RTIntersection& isect );
	                                  
	virtual void      getNormal( const RTPoint3D& p, RTVector3D& v );
};



#endif
