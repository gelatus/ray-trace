// ==============================================================================
// Project :
// File    : RTTypes.cp
// Purpose : 
//
// Author  : Mario Garcia
// Date    :   
// =============================================================================

// =============================== INCLUDES ====================================

#include "RTTypes.h"

// ============================== PUBLIC FUNCTIONS ================================

std::istream& operator>>(std::istream& in, RTColorRGB& color) 
{
	in >> color.r >> color.g >> color.b;
	return in;
}	


std::istream& operator>>(std::istream& in, RTPoint3D& point) 
{
	in >> point.x >> point.y >> point.z;
	return in;
}	


std::istream& operator>>(std::istream& in, RTVector3D& vec) 
{
	in >> vec.x >> vec.y >> vec.z;
	return in;
}	


std::istream& operator>>(std::istream& in, RTCamera& camera) 
{
	in >> camera.eye;
	in >> camera.up;
	in >> camera.lookAt;
	in >> camera.dist;
	in >> camera.width;
	in >> camera.height;
	in >> camera.pixelsWidth;
	in >> camera.pixelsHeight;
	return in;
}


std::istream& operator>>(std::istream& in, RTPointLight& lt) 
{
	in >> lt.location;
	in >> lt.color;
	return in;
}	
