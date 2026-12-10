#ifndef WE_GEO_POINT4F
#define WE_GEO_POINT4F

#include <cmath>

namespace we::geo {
	class Point4 {
	public:
		float w;
		float x;
		float y;
		float z;
		
		Point4();
		Point4(float w, float x, float y, float z);
		
		explicit Point4(const Vector4& vec);
		explicit Point4(const Quaternion& quat);
		
		/// Returns the vector from another point to this point.
		Vector4 from(const Point4& source) const;
		/// Returns the vector from this point to another point.
		Vector4 to(const Point4& destination) const;
		
		/// Returns the distance between two points.
		friend float distance(const Point4& lhs, const Point4& rhs);
		
		/// Linearly interpolate between two points.
		friend Point4 lerp(const Point4& lhs, const Point4& rhs, float t);
		
		/// Linearly interpolate between three points.
		/// Provide three points and the weights of each.
		friend Point4 lerp(const Point4& a, const Point4& b, const Point4& c, float ta, float tb, float tc);
		
		/// Round each coordinate down.
		void floor();
		
		/// Round each coordinate up.
		void ceil();
		
		/// Round each coordinate to the nearest integer.
		void round();
		
		// Operators accepting l-values.
		// Comparison
		friend bool operator== (const Point4& lhs, const Point4& rhs);
		friend bool operator!= (const Point4& lhs, const Point4& rhs);
		
		friend bool approx_equal(const Point4& lhs, const Point4& rhs, float epsilon);
		
		// Arithmetic
		friend Vector4 operator- (const Point4& lhs, const Point4& rhs);
		
		// Translation
		friend Point4 operator+ (const Point4& lhs, const Vector4& rhs);
		friend Point4 operator+ (const Vector4& lhs, const Point4& rhs);
		
		friend Point4 operator- (const Point4& lhs, const Vector4& rhs);
		friend Point4 operator- (const Vector4& lhs, const Point4& rhs);
		
		// Scaling
		friend Point4 operator* (const Point4& lhs, const Vector4& rhs);
		friend Point4 operator* (const Vector4& lhs, const Point4& rhs);
		
		friend Point4 operator/ (const Point4& lhs, const Vector4& rhs);
		friend Point4 operator/ (const Vector4& lhs, const Point4& rhs);
		
		friend Point4 operator* (const Point4& lhs, float rhs);
		friend Point4 operator* (float lhs, const Point4& rhs);
		
		friend Point4 operator/ (const Point4& lhs, float rhs);
		friend Point4 operator/ (float lhs, const Point4& rhs);
		
		// Swizzling
		Point2 wx() const; Point2 wy() const; Point2 wz() const;
		Point2 xy() const; Point2 xz() const; Point2 yz() const;
		
		Point2 xw() const; Point2 yw() const; Point2 zw() const;
		Point2 yx() const; Point2 zx() const; Point2 zy() const;
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point4& vec);
		
		static const Point4 INVALID;
		static const Point4 ZERO;
		static const Point4 ONES;
	};
}

#endif