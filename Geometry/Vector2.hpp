#ifndef WE_GEO_VECTOR2F
#define WE_GEO_VECTOR2F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 2D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector2 {
	public:
		float x;
		float y;
		
		Vector2();
		Vector2(float x, float y);
		
		explicit Vector2(const Point2& vec);
		explicit Vector2(const Complex& vec);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		// Vector Ops (non-operator overloads) accepting an l-value ref.
		friend float dot(const Vector2& lhs, const Vector2& rhs);
		
		friend float cross(const Vector2& lhs, const Vector2& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector2& lhs, const Vector2& rhs);
		
		Vector2 normalized() const&;
		friend Vector2 fabs(const Vector2& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		Vector2 normalized() &&;
		friend Vector2 fabs(Vector2&& vec);
		
		/// Linearly interpolate between two vectors.
		friend Vector2 lerp(const Vector2& lhs, const Vector2& rhs, float t);
		
		/// Linearly interpolate between three vectors.
		/// Supply three vectors and the weights of each.
		friend Vector2 lerp(const Vector2& a, const Vector2& b, const Vector2& c, float ta, float tb, float tc);
		
		// Comparisons
		friend bool operator == (const Vector2& lhs, const Vector2& rhs);
		friend bool operator != (const Vector2& lhs, const Vector2& rhs);
		
		// TODO: Lexicographic comparison
		
		/// Compares a float to magnitude
		/// Note these methods do invoke sqrt() to avoid under/overflow. They're not meant to be performant.
		friend bool operator< (const Vector2& lhs, float rhs);
		friend bool operator> (const Vector2& lhs, float rhs);
		friend bool operator< (float lhs, const Vector2& rhs);
		friend bool operator> (float lhs, const Vector2& rhs);
		
		friend bool operator<= (const Vector2& lhs, float rhs);
		friend bool operator>= (const Vector2& lhs, float rhs);
		friend bool operator<= (float lhs, const Vector2& rhs);
		friend bool operator>= (float lhs, const Vector2& rhs);
		
		friend bool approx_equal(const Vector2& lhs, const Vector2& rhs, float epsilon);
		
		/// Returns true if EITHER COMPONENT is NAN.
		friend bool isnan(const Vector2& vec);
		
		// Operator overloads accepting l-value refs.
		friend Vector2 operator- (const Vector2& vec);
		
		friend Vector2 operator+ (const Vector2& lhs, const Vector2& rhs);
		friend Vector2 operator- (const Vector2& lhs, const Vector2& rhs);
		friend Vector2 operator* (const Vector2& lhs, const Vector2& rhs);
		friend Vector2 operator/ (const Vector2& lhs, const Vector2& rhs);
		
		void operator+= (const Vector2& rhs);
		void operator-= (const Vector2& rhs);
		void operator*= (const Vector2& rhs);
		void operator/= (const Vector2& rhs);
		
		friend Vector2 operator* (const Vector2& lhs, float rhs);
		friend Vector2 operator* (float lhs, const Vector2& rhs);
		friend Vector2 operator/ (const Vector2& lhs, float rhs);
		friend Vector2 operator/ (float lhs, const Vector2& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Operator overloads accepting r-value refs.
		// Arithmetic
		friend Vector2 operator- (Vector2&& vec);
		
		friend Vector2 operator+ (const Vector2& lhs, Vector2&& rhs);
		friend Vector2 operator- (const Vector2& lhs, Vector2&& rhs);
		friend Vector2 operator* (const Vector2& lhs, Vector2&& rhs);
		friend Vector2 operator/ (const Vector2& lhs, Vector2&& rhs);
		
		friend Vector2 operator* (Vector2&& lhs, float rhs);
		friend Vector2 operator* (float lhs, Vector2&& rhs);
		friend Vector2 operator/ (Vector2&& lhs, float rhs);
		friend Vector2 operator/ (float lhs, Vector2&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector2& vec);
		
		static const Vector2 INVALID;
		static const Vector2 ZERO;
		static const Vector2 ONES;
	};
}

#endif