#ifndef WE_GEO_VECTOR4F
#define WE_GEO_VECTOR4F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 4D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector4f {
	public:
		float w;
		float x;
		float y;
		float z;
		
		Vector4f();
		Vector4f(float w, float x, float y, float z);
		
		explicit Vector4f(const Point4f& vec);
		explicit Vector4f(const Quaternion& quat);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		// Vector Ops (non-operator overloads)
		friend float dot(const Vector4f& lhs, const Vector4f& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector4f& lhs, const Vector4f& rhs);
		
		Vector4f normalized() const&;
		friend Vector4f fabs(const Vector4f& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		Vector4f normalized() &&;
		friend Vector4f fabs(Vector4f&& vec);
		
		// Comparisons
		friend bool operator == (const Vector4f& lhs, const Vector4f& rhs);
		friend bool operator != (const Vector4f& lhs, const Vector4f& rhs);
		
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
		
		/// Returns true if ANY COMPONENT is NAN.
		friend bool isnan(const Vector4f& vec);
		
		// Overloads accepting l-value refs.
		friend Vector4f operator- (const Vector4f& vec);
		
		friend Vector4f operator+ (const Vector4f& lhs, const Vector4f& rhs);
		friend Vector4f operator- (const Vector4f& lhs, const Vector4f& rhs);
		friend Vector4f operator* (const Vector4f& lhs, const Vector4f& rhs);
		friend Vector4f operator/ (const Vector4f& lhs, const Vector4f& rhs);
		
		void operator+= (const Vector4f& rhs);
		void operator-= (const Vector4f& rhs);
		void operator*= (const Vector4f& rhs);
		void operator/= (const Vector4f& rhs);
		
		friend Vector4f operator* (const Vector4f& lhs, float rhs);
		friend Vector4f operator* (float lhs, const Vector4f& rhs);
		friend Vector4f operator/ (const Vector4f& lhs, float rhs);
		friend Vector4f operator/ (float lhs, const Vector4f& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Overloads accepting r-value refs.
		// Arithmetic
		friend Vector4f operator- (Vector4f&& vec);
		
		friend Vector4f operator+ (const Vector4f& lhs, Vector4f&& rhs);
		friend Vector4f operator- (const Vector4f& lhs, Vector4f&& rhs);
		friend Vector4f operator* (const Vector4f& lhs, Vector4f&& rhs);
		friend Vector4f operator/ (const Vector4f& lhs, Vector4f&& rhs);
		
		friend Vector4f operator* (Vector4f&& lhs, float rhs);
		friend Vector4f operator* (float lhs, Vector4f&& rhs);
		friend Vector4f operator/ (Vector4f&& lhs, float rhs);
		friend Vector4f operator/ (float lhs, Vector4f&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector4f& vec);
		
		// Constants
		static const Vector4f INVALID;
		static const Vector4f ZERO;
	};
}

#endif