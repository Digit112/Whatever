#ifndef WE_GEO_POINT2F
#define WE_GEO_POINT2F

#include <cmath>

namespace we::geo {
	class Point2 {
	public:
		float x;
		float y;
		
		Point2();
		Point2(float x, float y);
		
		explicit Point2(const Vector2&);
		explicit Point2(const Complex&);
		
		/// Returns the vector from another point to this point.
		Vector2 from(const Point2& source) const;
		/// Returns the vector from this point to another point.
		Vector2 to(const Point2& destination) const;
		
		/// Rotate couter-clockwise by theta radians.
		void rotate(float theta);
		
		/// Returns this point but rotated theta degress counter-clockwise.
		Point2 rotated(float theta) const&;
		Point2 rotated(float theta) &&;
		
		/// Returns the distance between two points.
		friend float distance(const Point2& lhs, const Point2& rhs);
		
		/// Linearly interpolate between two points.
		friend Point2 lerp(const Point2& lhs, const Point2& rhs, float t);
		
		/// Linearly interpolate between three points.
		/// Provide three points and the weights of each.
		friend Point2 lerp(const Point2& a, const Point2& b, const Point2& c, float ta, float tb, float tc);
		
		/// Round each coordinate down.
		void floor();
		
		/// Round each coordinate up.
		void ceil();
		
		/// Round each coordinate to the nearest integer.
		void round();
		
		// Comparison
		friend bool operator== (const Point2& lhs, const Point2& rhs);
		friend bool operator!= (const Point2& lhs, const Point2& rhs);
		
		friend bool approx_equal(const Point2& lhs, const Point2& rhs, float epsilon);
		
		// Operators accepting l-values.
		friend Vector2 operator- (const Point2& lhs, const Point2& rhs);
		
		// Translation
		friend Point2 operator+ (const Point2& lhs, const Vector2& rhs);
		friend Point2 operator+ (const Vector2& lhs, const Point2& rhs);
		
		friend Point2 operator- (const Point2& lhs, const Vector2& rhs);
		friend Point2 operator- (const Vector2& lhs, const Point2& rhs);
		
		// Scaling
		friend Point2 operator* (const Point2& lhs, const Vector2& rhs);
		friend Point2 operator* (const Vector2& lhs, const Point2& rhs);
		
		friend Point2 operator/ (const Point2& lhs, const Vector2& rhs);
		friend Point2 operator/ (const Vector2& lhs, const Point2& rhs);
		
		friend Point2 operator* (const Point2& lhs, float rhs);
		friend Point2 operator* (float lhs, const Point2& rhs);
		
		friend Point2 operator/ (const Point2& lhs, float rhs);
		friend Point2 operator/ (float lhs, const Point2& rhs);
		
		// Swizzling
		Point2 yx();
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point2& vec);
		
		static const Point2 INVALID;
		static const Point2 ZERO;
		static const Point2 ONES;
	};
}

#endif