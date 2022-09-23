// ==============================================================================
// Project : CS354 - Assignment 3
// File    : RTMain.cp
// Purpose : Driver module for tracing routines
//
// Author  : Mario Garcia
// Date    : May 1996
// =============================================================================

// =============================== INCLUDES ====================================

#include "RTTypes.h"
#include "RTTrace.h"
#include "RTMath.h"
#include "RTSphere.h"
#include "RTWorld.h"
#include <math.h>
#include <iostream>
#include <fstream>

// ============================== DECLARATIONS =================================

// =========================
//    CONSTANTS
// =========================
const RTColorRGB white(1.0,1.0,1.0);
const RTColorRGB black(0.0, 0.0, 0.0);

// =========================
//    GLOBAL VARIABLES
// =========================
extern RTColorRGB gAmbientColor;
extern RTColorRGB gBackgroundColor;
extern int        gMaxDepth;

// =========================
//    STATIC VARIABLES
// =========================


// =========================
//   FUNCTION PROTOTYPES
// =========================
RTStatus RenderScene(const RTWorld& scene, const char *outfile);


// ****************************** MAIN ****************************

int main(int argc, char *argv[])
{
   RTWorld  scene;
   
   // get command-line arguments
   if ( argc != 3 ) {
      std::cout << "usage: input_file output_file\n";
      return 1;
   }
   
   // read scene
   if ( scene.read(argv[1]) != kSuccess ) {
      std::cerr << "Error reading input file\n";
      return 1;
   }
   
   // copy to global variables
   gMaxDepth = scene.maxDepth;
   gAmbientColor = scene.ambientColor;
   gBackgroundColor = scene.backgroundColor;
   
   // render scene
   if ( RenderScene(scene, argv[2]) != kSuccess ) {
      return 1;
   }
   
   return 0;
}


// ******************** LOCAL FUNCTION DEFINITIONS **************************

RTStatus RenderScene(const RTWorld& scene, const char *outfile)
{
   int           row, col;
   float         xmin, ymin, x, y, z;
   float         dx, dy, dz;
   RTRay3D       ray;
   RTColorRGB    color;
   float         maxColorVal = 1e-7;
   float         *red, *green, *blue;
   long          numElements, index;
   
   std::ofstream output(outfile);
   if ( !output.is_open() ) {
      std::cerr << "Can't open " << outfile << " for output\n";
      return kFailure;
   }
   
   // write file header
   output << "P3 # " << outfile << std::endl;
   output << scene.camera.pixelsWidth << ' ' 
      << scene.camera.pixelsHeight << ' ' 
      << 255 << std::endl;
   
   // set up camera
   xmin = scene.camera.eye.x - 0.5*scene.camera.width;
   ymin = scene.camera.eye.y - 0.5*scene.camera.height;
   
   dx = scene.camera.width/scene.camera.pixelsWidth;
   dy = scene.camera.height/scene.camera.pixelsHeight;
   z = scene.camera.dist;
   
   numElements = scene.camera.pixelsWidth * scene.camera.pixelsHeight;
   red   = new float[numElements];
   green = new float[numElements];
   blue  = new float[numElements];
   
   if ( red == 0 || green == 0 || blue == 0 ) {
      std::cerr << "Not enough memory to run with current settings\n";
      return kFailure;
   }
   
   // trace one ray for each pixel and write pixel out
   index = 0;
   ray.origin = scene.camera.eye;
   for ( row = scene.camera.pixelsHeight-1; row >= 0; row-- ) {
      y = ymin + row*dy;
      for ( col = 0; col < scene.camera.pixelsWidth; col++ ) {
	 x = xmin + col*dx;
	 ray.direction.x = x;
	 ray.direction.y = y;
	 ray.direction.z = z;
	 RTVector3D_Normalize(ray.direction, ray.direction);
	 RT_Trace(scene.objects, scene.lights, ray, 1, color);
	 
	 if ( color.r > maxColorVal ) maxColorVal = color.r;
	 if ( color.g > maxColorVal ) maxColorVal = color.g;
	 if ( color.b > maxColorVal ) maxColorVal = color.b;
	 
	 red[index] = color.r;
	 green[index] = color.g;
	 blue[index] = color.b;
	 index++;
      }
   }
   
   // write out scaled color values
   float scalingFactor = 1.0/maxColorVal;
   for ( index = 0; index < numElements; index++ ) {
      output << int(red[index] * 255 * scalingFactor) << ' ' 
	 << int(green[index] * 255 * scalingFactor) << ' ' 			
	 << int(blue[index] * 255 * scalingFactor) << '\n';
   }
   
   // close file, free memory and return
   output.close();
   
   delete[] red;
   delete[] green;
   delete[] blue;
   
   return kSuccess;
}
