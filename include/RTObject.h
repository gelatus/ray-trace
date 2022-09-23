// ==============================================================================
// Project :
// File    : RTObject.h
// Purpose :
//
// Author  : Mario Garcia
// Date    :   
// =============================================================================

#ifndef _H_RT_OBJECT
#define _H_RT_OBJECT

#include "RTTypes.h"

// =============================== RTObject ====================================

class RTObject {
protected:

	// Private data
	RTObjectType _type;
	RTColorRGB   _ambientColor;
	RTColorRGB   _diffuseColor;
	RTColorRGB   _specularColor;
	float        _transmissionCoefficient;
	float        _refractionIndex;
	float        _shininess;
	
public:

	// Constructors
	RTObject(RTObjectType type) { 
		_type = type;
		_ambientColor.r = _ambientColor.g = _ambientColor.b = 0.2;
		_diffuseColor.r = _diffuseColor.g = _diffuseColor.b = 0.8;
		_specularColor.r = _specularColor.g = _specularColor.b = 0.0;
		_transmissionCoefficient = 0.0;
		_refractionIndex  = 1.0;     
		_shininess = 1.0;
	}
	
	// Destructor
	virtual ~RTObject() {}
	
	// Accessors
	RTObjectType        type() const                    { return _type; }
	const RTColorRGB&   ambientColor() const            { return _ambientColor; }
	const RTColorRGB&   diffuseColor() const            { return _diffuseColor; }
	const RTColorRGB&   specularColor() const           { return _specularColor; }
	float               transmissionCoefficient() const { return _transmissionCoefficient; }        
	float               refractionIndex() const         { return _refractionIndex; }
	float               shininess() const               { return _shininess; }
	
	// Methods

	virtual RTBoolean  rayIntersect( const RTRay3D& ray, 
	                                 RTIntersection& isect ) { return kFalse; }

	virtual void getNormal(const RTPoint3D& p, RTVector3D& nVector) { }

	// Modifiers
	
	void setAmbientColor(const RTColorRGB& color)      { _ambientColor = color; }	
	void setAmbientColor(float r, float g, float b) {
		_ambientColor.r = r;
		_ambientColor.g = g;
		_ambientColor.b = b;
	}
	
	void setDiffuseColor(const RTColorRGB& color)      { _diffuseColor = color; }	
	void setDiffuseColor(float r, float g, float b) {
		_ambientColor.r = r;
		_ambientColor.g = g;
		_ambientColor.b = b;
	}

	void setSpecularColor(const RTColorRGB& color)      { _specularColor = color; }	
	void setSpecularColor(float r, float g, float b) {
		_specularColor.r = r;
		_specularColor.g = g;
		_specularColor.b = b;
	}

	void setTransmissionCoefficient(float ktran) { _transmissionCoefficient = ktran; }

	void setRefractionIndex(float krefr)         { _refractionIndex = krefr; }

	void setShininess(float shininess)           { _shininess = shininess; }	
};


typedef std::list<RTObject*> RTObjectList;



#endif
