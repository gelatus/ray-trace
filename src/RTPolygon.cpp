// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTPolygon.cp
// Purpose : Implementation file for geometry objects used in ray tracer
//
// Author  : Mario Garcia
// Date    : May 1996
// =============================================================================

// =============================== INCLUDES ====================================

#include "RTPolygon.h"
#include "RTMath.h"
#include <math.h>

// =============================== CONSTANTS ===================================

const float kTolerance = 1e-4;   // For 'zero' tests
const int MAX_POLY_VERTICES = 4;
enum { XC, YC, ZC };             // used to determine what coordinate to drop
                                 // in plane intersection computation

// ================================ RTPolygon ====================================


// -------------------------------------------------------------------------------------
// RTPolygon:: rayIntersect
// Compute the intersections between a ray and the polygon
// This routine uses Glassner's algorithm as it appears in "Introduction to Ray Tracing"
// -------------------------------------------------------------------------------------
RTBoolean  RTPolygon::rayIntersect( const RTRay3D& ray, RTIntersection& isect )
{
	RTPoint2D vert2D[MAX_POLY_VERTICES];  // projection of vertices onto plane
	RTPoint2D pt2D;          // projected intersection between ray and polygon's plane 
	int       i, a, b;       // loop counters
	int       sh, nsh;       // sign holders for interior test
	int       nc = 0;        // counter for interior test (odd->in, even->out)
	float     numerator,
	          denominator;
	float     t;             // parameter for ray intersection point
	
	// determine the intersection of the ray with the polygon's plane
	// using algorithm in Foley pp. 703
	
	denominator = RTVector3D_Dot(_plane.normal, ray.direction);
	
	// if the dot product is zero then the ray and the plane are
	// paralell and don't intersect
	
	if ( fabs(denominator) < kTolerance )
		return kFalse;
		
	numerator = _plane.normal.x * ray.origin.x +
	            _plane.normal.y * ray.origin.y +
	            _plane.normal.z * ray.origin.z +
	            _plane.constant;
	            
	t =  -numerator/denominator;
	if ( t < kTolerance )
		return kFalse;
	
	isect.p.x = ray.origin.x + t*ray.direction.x;
	isect.p.y = ray.origin.y + t*ray.direction.y;
	isect.p.z = ray.origin.z + t*ray.direction.z;
	isect.obj = this;
	isect.enter = kTrue;
	isect.krefr = 1.0;
	
	// project the vertices and the intersection point onto the dominant
	// coordinate's plane, creating a two-dimensional list of vertices
	
	
	switch (_dominantCoord) {
		case XC:
			for ( i = 0; i < _numVertices; i++ ) {
				vert2D[i].x = _vertices[i].y;
				vert2D[i].y = _vertices[i].z;
			}
			pt2D.x = isect.p.y;
			pt2D.y = isect.p.z;
			break;
			
		case YC:
			for ( i = 0; i < _numVertices; i++ ) {
				vert2D[i].x = _vertices[i].x;
				vert2D[i].y = _vertices[i].z;
			}
			pt2D.x = isect.p.x;
			pt2D.y = isect.p.z;
			break;

		case ZC:
			for ( i = 0; i < _numVertices; i++ ) {
				vert2D[i].x = _vertices[i].x;
				vert2D[i].y = _vertices[i].y;
			}
			pt2D.x = isect.p.x;
			pt2D.y = isect.p.y;
			break;
	}
	
	// translate the polygon so that the intersection point is at the origin
	
	for ( i=0; i < _numVertices; i++ ) {
		vert2D[i].x -= pt2D.x;
		vert2D[i].y -= pt2D.y;
	}
	
	// set the sign holder 'sh' as a function of the first vertex of the first edge
	
	if ( vert2D[0].y < 0 )
		sh = -1;
	else
		sh = 1;
		
	// for each edge of the polygon formed by the points vert2D[a] and vert2D[b]
	// where a=0,..,numVertices-1; and b=(a + 1) mod numVertices
	
	for ( a = 0; a < _numVertices; a++ ) {
	
		// set the sign of the next sign holder 'nsh' to -1 if vert2D[b].y is negative
		// or to +1 if it is zero or positive
		b = (a + 1) % _numVertices;
		if (vert2D[b].y < 0 )
			nsh = -1;
		else 
			nsh = 1;
			
		// if 'sh' not equal to 'nsh':
		if ( sh != nsh ) {
			// if vert2D[a].x is positive and vert2D[b].x is positive, then the line
			// must cross the positive X axis, so 'nc = nc + 1'
			if ( (vert2D[a].x > 0.) && (vert2D[b].x > 0.) )  {
				nc++;
			}
			
			// else if either vert2D[a].x is positive or vert2D[b].x is positive
			// then the line might cross, so compute intersection on X axis
			else if ( (vert2D[a].x > 0.) || (vert2D[b].x > 0.) ) {
				if ( vert2D[a].x-vert2D[a].y*(vert2D[b].x-vert2D[a].x) /
				     (vert2D[b].y-vert2D[a].y) > 0. ) nc++;
			}
			
			sh = nsh;
		}
	}	
		
	// if nc is odd, the point is inside the polygon, else it is outside
	if (nc % 2 != 0)
		return kTrue;
	else	
		return kFalse;
}


// ----------------------------------------------------------------------------
// RTPolygon::getNormal
// ----------------------------------------------------------------------------
void RTPolygon::getNormal(const RTPoint3D& , RTVector3D& nVector)
{
	nVector = _plane.normal;
}


// ----------------------------------------------------------------------------
// RTPolygon::computePlaneEquation
// ----------------------------------------------------------------------------
RTStatus RTPolygon::computePlaneEquation()
{
	// to compute the plane equation we need at least 3 non-colinear vertices
	if( _numVertices < 3 )
		return kFailure;
		
	// compute the normal to the plane with the first 3 vertices
	// Note that we are assuming that these are not colinear
	RTVector3D v1, v2;
	RTPoint3D_Subtract(_vertices[1], _vertices[0], v1);
	RTPoint3D_Subtract(_vertices[1], _vertices[2], v2);
	RTVector3D_Cross(v1, v2, _plane.normal);
	RTVector3D_Normalize(_plane.normal, _plane.normal);
	
	// compute the constant term by plugging in one of the vertices in
	// the plane equation
	
	_plane.constant = -( _plane.normal.x * _vertices[1].x + 
	                     _plane.normal.y * _vertices[1].y +
	                     _plane.normal.z * _vertices[1].z );

	// store the dominant coordinate to be used in ray intersection tests
		                     
	float ax = fabs(_plane.normal.x);
	float ay = fabs(_plane.normal.y);
	float az = fabs(_plane.normal.z);
	
	_dominantCoord = XC;
	float maxCoord = ax;
	if ( ay > maxCoord ) {
		_dominantCoord = YC;
		maxCoord = ay;
	}
	
	if ( az > maxCoord ) {
		_dominantCoord = ZC;
		maxCoord = az;
	}

	return kSuccess;
}


// ----------------------------------------------------------------------------
// operator>>
// Read polygon data from input stream
// ----------------------------------------------------------------------------
std::istream& operator>>(std::istream& in, RTPolygon& poly)
{
	// read polygon vertices
	in >> poly._numVertices;
	poly._vertices = new RTPoint3D[poly._numVertices];
	for ( int i = 0; i < poly._numVertices; i++ ) {
		in >> poly._vertices[i];
	}	
	poly.computePlaneEquation();
	
	// read material properties
	in >> poly._ambientColor;
	in >> poly._diffuseColor;
	in >> poly._specularColor;
	in >> poly._transmissionCoefficient;
	in >> poly._refractionIndex;
	in >> poly._shininess;
	return in;
}
