#ifndef WE_GEO_POINT3F
#define WE_GEO_POINT3F

#include <cmath>

namespace we::geo {
	class Point3f {
	public:
		float x;
		float y;
		float z;
		
		Point3f();
		Point3f(float x, float y, float z);
		
		explicit Point3f(const Vector3f& vec);
		
		/// Returns the vector from another point to this point.
		Vector3f from(const Point3f& source) const;
		/// Returns the vector from this point to another point.
		Vector3f to(const Point3f& destination) const;
		
		/// Rotate around the axis by theta radians. Axis must be normalized!
		/// Point your right thumb in the direction of the axis and your fingers curl in the direction of the rotation.
		void rotate(const Vector3f& axis, float theta);
		
		/// Returns this point but rotated theta degress counter-clockwise.
		Point3f rotated(const Vector3f& axis, float theta) const&;
		Point3f rotated(const Vector3f& axis, float theta) &&;
		
		/// Returns the distance between two points.
		friend float distance(const Point3f& lhs, const Point3f& rhs);
		
		// Operators accepting l-values.
		// Comparison
		friend bool operator== (const Point3f& lhs, const Point3f& rhs);
		friend bool operator!= (const Point3f& lhs, const Point3f& rhs);
		
		// Lexicographic comparison ensures strict ordering
		/// Lexicographic less-than
		friend bool operator< (const Point3f& lhs, const Point3f& rhs);
		friend bool operator> (const Point3f& lhs, const Point3f& rhs);
		
		friend bool operator<= (const Point3f& lhs, const Point3f& rhs);
		friend bool operator>= (const Point3f& lhs, const Point3f& rhs);
		
		// Arithmetic
		friend Vector3f operator- (const Point3f& lhs, const Point3f& rhs);
		
		// Translation
		friend Point3f operator+ (const Point3f& lhs, const Vector3f& rhs);
		friend Point3f operator+ (const Vector3f& lhs, const Point3f& rhs);
		
		friend Point3f operator- (const Point3f& lhs, const Vector3f& rhs);
		friend Point3f operator- (const Vector3f& lhs, const Point3f& rhs);
		
		// Scaling
		friend Point3f operator* (const Point3f& lhs, const Vector3f& rhs);
		friend Point3f operator* (const Vector3f& lhs, const Point3f& rhs);
		
		friend Point3f operator/ (const Point3f& lhs, const Vector3f& rhs);
		friend Point3f operator/ (const Vector3f& lhs, const Point3f& rhs);
		
		friend Point3f operator* (const Point3f& lhs, float rhs);
		friend Point3f operator* (float lhs, const Point3f& rhs);
		
		friend Point3f operator/ (const Point3f& lhs, float rhs);
		friend Point3f operator/ (float lhs, const Point3f& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point3f& vec);
		
		static const Point3f INVALID;
		static const Point3f ZERO;
	};
}

#endif