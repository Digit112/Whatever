#ifndef WE_GEO_POINT4F
#define WE_GEO_POINT4F

#include <cmath>

namespace we::geo {
	class Point4f {
	public:
		float w;
		float x;
		float y;
		float z;
		
		Point4f();
		Point4f(float w, float x, float y, float z);
		
		explicit Point4f(const Vector4f& vec);
		explicit Point4f(const Quaternion& quat);
		
		/// Returns the vector from another point to this point.
		Vector4f from(const Point4f& source) const;
		/// Returns the vector from this point to another point.
		Vector4f to(const Point4f& destination) const;
		
		/// Returns the distance between two points.
		friend float distance(const Point4f& lhs, const Point4f& rhs);
		
		// Operators accepting l-values.
		// Comparison
		friend bool operator== (const Point4f& lhs, const Point4f& rhs);
		friend bool operator!= (const Point4f& lhs, const Point4f& rhs);
		
		// Lexicographic comparison ensures strict ordering
		/// Lexicographic less-than
		friend bool operator< (const Point4f& lhs, const Point4f& rhs);
		friend bool operator> (const Point4f& lhs, const Point4f& rhs);
		
		friend bool operator<= (const Point4f& lhs, const Point4f& rhs);
		friend bool operator>= (const Point4f& lhs, const Point4f& rhs);
		
		// Arithmetic
		friend Vector4f operator- (const Point4f& lhs, const Point4f& rhs);
		
		// Translation
		friend Point4f operator+ (const Point4f& lhs, const Vector4f& rhs);
		friend Point4f operator+ (const Vector4f& lhs, const Point4f& rhs);
		
		friend Point4f operator- (const Point4f& lhs, const Vector4f& rhs);
		friend Point4f operator- (const Vector4f& lhs, const Point4f& rhs);
		
		// Scaling
		friend Point4f operator* (const Point4f& lhs, const Vector4f& rhs);
		friend Point4f operator* (const Vector4f& lhs, const Point4f& rhs);
		
		friend Point4f operator/ (const Point4f& lhs, const Vector4f& rhs);
		friend Point4f operator/ (const Vector4f& lhs, const Point4f& rhs);
		
		friend Point4f operator* (const Point4f& lhs, float rhs);
		friend Point4f operator* (float lhs, const Point4f& rhs);
		
		friend Point4f operator/ (const Point4f& lhs, float rhs);
		friend Point4f operator/ (float lhs, const Point4f& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point4f& vec);
		
		static const Point4f INVALID;
		static const Point4f ZERO;
	};
}

#endif