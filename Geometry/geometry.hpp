#ifndef WE_GEO
#define WE_GEO

namespace we::geo {
	class Vector2f;
	class Vector3f;
	class Vector4f;

	class Point2f;
	class Point3f;
	class Point4f;

	class Complex;
	class Quaternion;
}

// Vector + Point Headers
#include "Vector2f.hpp"
#include "Vector3f.hpp"
#include "Vector4f.hpp"

#include "Point2f.hpp"
#include "Point3f.hpp"
#include "Point4f.hpp"

// Complex + Quaternion Headers
#include "Complex.hpp"
#include "Quaternion.hpp"

// Vector + Point Implementation
#include "Vector2f.cpp"
#include "Vector3f.cpp"
#include "Vector4f.cpp"

#include "Point2f.cpp"
#include "Point3f.cpp"
#include "Point4f.cpp"

// Complex + Quaternion Implementation
#include "Complex.cpp"
#include "Quaternion.cpp"

#endif