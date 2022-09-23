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
#include <string.h>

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
	char      buf[256];
	RTBoolean done = kFalse;
	
	std::ifstream input(path);
	if ( !input.is_open() )
		return kFailure;
		
	// 	read objects from file
	while ( input >> buf && !done) {
		if ( strcmp(buf,"CAMERA") == 0 )
			input >> camera;
		else if ( strcmp(buf,"AMBIENT") == 0 )
			input >> ambientColor;
		else if ( strcmp(buf,"BACKGROUND") == 0 )
			input >> backgroundColor;
		else if ( strcmp(buf,"MAX_DEPTH") == 0 )
			input >> maxDepth;
		else if ( strcmp(buf,"LIGHT") == 0 ) {
			RTPointLight *light = new RTPointLight;
			input >> *light;
			lights.push_back(light);
		} 
		else if ( strcmp(buf,"SPHERE") == 0 ) {
			RTSphere *sphere = new RTSphere;
			input >> *sphere;
			objects.push_back(sphere);
		} 
		else if ( strcmp(buf,"POLYGON") == 0 ) {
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
