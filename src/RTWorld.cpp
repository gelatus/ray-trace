// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTWorld.cp
// Purpose : Scene description class for ray tracer
//
// Author  : Mario Garcia
// Date    : May 1996
// =============================================================================

// =============================== INCLUDES ====================================

#include "RTWorld.h"
#include "RTTypes.h"
#include "RTObject.h"
#include "RTPolygon.h"
#include "RTSphere.h"
#include <fstream>
#include <string>

using std::string;

// ============================ IMPLEMENTATION ==================================

// -----------------------
// RTWorld::RTWorld
// Default constructor
// -----------------------
RTWorld::RTWorld()
{
	camera.eye.set(0.0, 0.0, 0.0);
	camera.up.set(0.0, 1.0, 0.0);
	camera.lookAt.set(0.0, 0.0, 1.0);
	camera.dist = 2.0;
	camera.width = 2.0;
	camera.height = 2.0;
	camera.pixelsWidth =100;
	camera.pixelsHeight = 100;
	
	backgroundColor.set(0.5, 0.5, 0.5);
	ambientColor.set(0.8, 0.8, 0.8);
	maxDepth = 5;
}

// -----------------------
// RTWorld::~RTWorld
// Destructor
// -----------------------
RTWorld::~RTWorld()
{
	RTObjectList::iterator objIter = objects.begin();
	while ( objIter != objects.end() ) {
		delete *objIter;
		objIter++;
	}
	
	RTLightList::iterator lightIter = lights.begin();
	while ( lightIter != lights.end() ) {
		delete *lightIter;
		lightIter++;
	}
}


// -----------------------
// RTWorld::read
// Read scene from file
// -----------------------
RTStatus RTWorld::read(const char *path)
{
	string buf;
	RTBoolean done = kFalse;
	
	std::ifstream input(path);
	if ( !input.is_open() )
		return kFailure;
		
	// 	read objects from file
	while ( input >> buf && !done) {
		if ( buf == "CAMERA" )
			input >> camera;
		else if ( buf == "AMBIENT" )
			input >> ambientColor;
		else if ( buf == "BACKGROUND" )
			input >> backgroundColor;
		else if ( buf == "MAX_DEPTH" )
			input >> maxDepth;
		else if ( buf == "LIGHT" ) {
			RTPointLight *light = new RTPointLight;
			input >> *light;
			lights.push_back(light);
		} 
		else if ( buf == "SPHERE" ) {
			RTSphere *sphere = new RTSphere;
			input >> *sphere;
			objects.push_back(sphere);
		} 
		else if ( buf == "POLYGON" ) {
			RTPolygon *poly = new RTPolygon;
			input >> *poly;
			objects.push_back(poly);
		} 
		else {
			done = kTrue;
		}
	}
	
	return kSuccess;
}
