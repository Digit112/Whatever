#ifndef WE_GEO_VECTOR2F
#define WE_GEO_VECTOR2F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 2D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector2f {
	public:
		float x;
		float y;
		
		Vector2f();
		Vector2f(float x, float y);
		
		explicit Vector2f(const Point2f& vec);
		explicit Vector2f(const Complex& vec);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		// Vector Ops (non-operator overloads) accepting an l-value ref.
		friend float dot(const Vector2f& lhs, const Vector2f& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector2f& lhs, const Vector2f& rhs);
		
		Vector2f normalized() const&;
		friend Vector2f fabs(const Vector2f& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		Vector2f normalized() &&;
		friend Vector2f fabs(Vector2f&& vec);
		
		// Comparisons
		friend bool operator == (const Vector2f& lhs, const Vector2f& rhs);
		friend bool operator != (const Vector2f& lhs, const Vector2f& rhs);
		
		// TODO: Lexicographic comparison
		
		/// Compares a float to magnitude
		/// Note these methods do invoke sqrt() to avoid under/overflow. They're not meant to be performant.
		friend bool operator< (const Vector4f& lhs, float rhs);
		friend bool operator> (const Vector4f& lhs, float rhs);
		friend bool operator< (float lhs, const Vector4f& rhs);
		friend bool operator> (float lhs, const Vector4f& rhs);
		
		friend bool operator<= (const Vector4f& lhs, float rhs);
		friend bool operator>= (const Vector4f& lhs, float rhs);
		friend bool operator<= (float lhs, const Vector4f& rhs);
		friend bool operator>= (float lhs, const Vector4f& rhs);
		
		/// Returns true if EITHER COMPONENT is NAN.
		friend bool isnan(const Vector2f& vec);
		
		// Operator overloads accepting l-value refs.
		friend Vector2f operator- (const Vector2f& vec);
		
		friend Vector2f operator+ (const Vector2f& lhs, const Vector2f& rhs);
		friend Vector2f operator- (const Vector2f& lhs, const Vector2f& rhs);
		friend Vector2f operator* (const Vector2f& lhs, const Vector2f& rhs);
		friend Vector2f operator/ (const Vector2f& lhs, const Vector2f& rhs);
		
		void operator+= (const Vector2f& rhs);
		void operator-= (const Vector2f& rhs);
		void operator*= (const Vector2f& rhs);
		void operator/= (const Vector2f& rhs);
		
		friend Vector2f operator* (const Vector2f& lhs, float rhs);
		friend Vector2f operator* (float lhs, const Vector2f& rhs);
		friend Vector2f operator/ (const Vector2f& lhs, float rhs);
		friend Vector2f operator/ (float lhs, const Vector2f& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Operator overloads accepting r-value refs.
		// Arithmetic
		friend Vector2f operator- (Vector2f&& vec);
		
		friend Vector2f operator+ (const Vector2f& lhs, Vector2f&& rhs);
		friend Vector2f operator- (const Vector2f& lhs, Vector2f&& rhs);
		friend Vector2f operator* (const Vector2f& lhs, Vector2f&& rhs);
		friend Vector2f operator/ (const Vector2f& lhs, Vector2f&& rhs);
		
		friend Vector2f operator* (Vector2f&& lhs, float rhs);
		friend Vector2f operator* (float lhs, Vector2f&& rhs);
		friend Vector2f operator/ (Vector2f&& lhs, float rhs);
		friend Vector2f operator/ (float lhs, Vector2f&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector2f& vec);
		
		static const Vector2f INVALID;
		static const Vector2f ZERO;
	};
}

#endif