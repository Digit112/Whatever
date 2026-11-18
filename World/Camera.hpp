#ifndef WE_WOR_MODEL
#define WE_WOR_MODEL

class Camera : Object {
	float fov;
	
	geo::Point3f position;
	geo::Quaternion rotation;
	
	/// Default fov is 60 degrees.
	Camera(fov = std::numbers::pi / 3);
};

#include "Model.cpp"

#endif