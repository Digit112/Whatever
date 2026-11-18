#ifndef WE_GEO_POINT2F
#define WE_GEO_POINT2F

#include <cmath>

namespace we::geo {
	class Point2f {
	public:
		float x;
		float y;
		
		Point2f();
		Point2f(float x, float y);
		
		explicit Point2f(const Vector2f&);
		explicit Point2f(const Complex&);
		
		/// Returns the vector from another point to this point.
		Vector2f from(const Point2f& source) const;
		/// Returns the vector from this point to another point.
		Vector2f to(const Point2f& destination) const;
		
		/// Rotate couter-clockwise by theta radians.
		void rotate(float theta);
		
		/// Returns this point but rotated theta degress counter-clockwise.
		Point2f rotated(float theta) const&;
		Point2f rotated(float theta) &&;
		
		/// Returns the distance between two points.
		friend float distance(const Point2f& lhs, const Point2f& rhs);
		
		// Comparison
		friend bool operator== (const Point2f& lhs, const Point2f& rhs);
		friend bool operator!= (const Point2f& lhs, const Point2f& rhs);
		
		// Lexicographic comparison ensures strict ordering
		/// Lexicographic less-than
		friend bool operator< (const Point2f& lhs, const Point2f& rhs);
		friend bool operator> (const Point2f& lhs, const Point2f& rhs);
		
		friend bool operator<= (const Point2f& lhs, const Point2f& rhs);
		friend bool operator>= (const Point2f& lhs, const Point2f& rhs);
		
		// Operators accepting l-values.
		friend Vector2f operator- (const Point2f& lhs, const Point2f& rhs);
		
		// Translation
		friend Point2f operator+ (const Point2f& lhs, const Vector2f& rhs);
		friend Point2f operator+ (const Vector2f& lhs, const Point2f& rhs);
		
		friend Point2f operator- (const Point2f& lhs, const Vector2f& rhs);
		friend Point2f operator- (const Vector2f& lhs, const Point2f& rhs);
		
		// Scaling
		friend Point2f operator* (const Point2f& lhs, const Vector2f& rhs);
		friend Point2f operator* (const Vector2f& lhs, const Point2f& rhs);
		
		friend Point2f operator/ (const Point2f& lhs, const Vector2f& rhs);
		friend Point2f operator/ (const Vector2f& lhs, const Point2f& rhs);
		
		friend Point2f operator* (const Point2f& lhs, float rhs);
		friend Point2f operator* (float lhs, const Point2f& rhs);
		
		friend Point2f operator/ (const Point2f& lhs, float rhs);
		friend Point2f operator/ (float lhs, const Point2f& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point2f& vec);
		
		static const Point2f INVALID;
		static const Point2f ZERO;
	};
}

#endif