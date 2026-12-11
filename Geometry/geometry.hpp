#ifndef WE_GEO
#define WE_GEO

#include <memory>

namespace we::geo {
	class Vector2;
	class Vector3;
	class Vector4;

	class Point2;
	class Point3;
	class Point4;

	class Complex;
	class Quaternion;

	class Affine3;
	class Projective3;

	class Rect2;
}

// Used for compile-time constructor selection for matrices.
struct RowMajor { explicit RowMajor() = default; };
struct ColMajor { explicit ColMajor() = default; };

inline constexpr RowMajor ROW_MAJOR{};
inline constexpr ColMajor COL_MAJOR{};

// Vector + Point Headers
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"

#include "Point2.hpp"
#include "Point3.hpp"
#include "Point4.hpp"

// Complex + Quaternion Headers
#include "Complex.hpp"
#include "Quaternion.hpp"

// Vector + Point Implementation
#include "Vector2.cpp"
#include "Vector3.cpp"
#include "Vector4.cpp"

#include "Point2.cpp"
#include "Point3.cpp"
#include "Point4.cpp"

// Complex + Quaternion Implementation
#include "Complex.cpp"
#include "Quaternion.cpp"

// Transform
#include "Linear3.hpp"
#include "Affine3.hpp"
#include "Projective3.hpp"

#include "Linear3.cpp"
#include "Affine3.cpp"
#include "Projective3.cpp"

// Abstract Shapes
#include "Rect2.hpp"

#include "Rect2.cpp"


namespace we::geo {
	// Prevent padding issues for reinterpret_cast
	static_assert(sizeof(Vector2) == sizeof(float[2]));
	static_assert(sizeof(Vector3) == sizeof(float[3]));
	static_assert(sizeof(Vector4) == sizeof(float[4]));

	static_assert(sizeof(Point2) == sizeof(float[2]));
	static_assert(sizeof(Point3) == sizeof(float[3]));
	static_assert(sizeof(Point4) == sizeof(float[4]));

	static_assert(sizeof(Linear3) == sizeof(float[9]));
	static_assert(sizeof(Affine3) == sizeof(float[12]));
	static_assert(sizeof(Projective3) == sizeof(float[16]));
	
	// Prevent alignment access issues for reinterpret_cast.
	static_assert(alignof(Vector2) <= alignof(float));
	static_assert(alignof(Vector3) <= alignof(float));
	static_assert(alignof(Vector4) <= alignof(float));
	
	static_assert(alignof(Point2) <= alignof(float));
	static_assert(alignof(Point3) <= alignof(float));
	static_assert(alignof(Point4) <= alignof(float));
	
	static_assert(alignof(Linear3) <= alignof(float));
	static_assert(alignof(Affine3) <= alignof(float));
	static_assert(alignof(Projective3) <= alignof(float));
}

#endif
