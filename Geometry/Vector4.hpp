#ifndef WE_GEO_VECTOR4F
#define WE_GEO_VECTOR4F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 4D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector4 {
	public:
		float x;
		float y;
		float z;
		float w;
		
		Vector4();
		Vector4(float x, float y, float z, float w);
		
		explicit Vector4(const Point4& vec);
		explicit Vector4(const Quaternion& quat);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		// Vector Ops (non-operator overloads)
		friend float dot(const Vector4& lhs, const Vector4& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector4& lhs, const Vector4& rhs);
		
		Vector4 normalized() const&;
		friend Vector4 fabs(const Vector4& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		Vector4 normalized() &&;
		friend Vector4 fabs(Vector4&& vec);
		
		friend Vector4 lerp(const Vector4& lhs, const Vector4& rhs, float t);
		
		/// Linearly interpolate between three vectors.
		/// Supply three vectors and the weights of each.
		friend Vector4 lerp(const Vector4& a, const Vector4& b, const Vector4& c, float ta, float tb, float tc);
		
		// Comparisons
		friend bool operator == (const Vector4& lhs, const Vector4& rhs);
		friend bool operator != (const Vector4& lhs, const Vector4& rhs);
		
		// TODO: Lexicographic comparison
		
		/// Compares a float to magnitude
		/// Note these methods do invoke sqrt() to avoid under/overflow. They're not meant to be performant.
		friend bool operator< (const Vector4& lhs, float rhs);
		friend bool operator> (const Vector4& lhs, float rhs);
		friend bool operator< (float lhs, const Vector4& rhs);
		friend bool operator> (float lhs, const Vector4& rhs);
		
		friend bool operator<= (const Vector4& lhs, float rhs);
		friend bool operator>= (const Vector4& lhs, float rhs);
		friend bool operator<= (float lhs, const Vector4& rhs);
		friend bool operator>= (float lhs, const Vector4& rhs);
		
		friend bool approx_equal(const Vector4& lhs, const Vector4& rhs, float epsilon);
		
		/// Returns true if ANY COMPONENT is NAN.
		friend bool isnan(const Vector4& vec);
		
		// Overloads accepting l-value refs.
		friend Vector4 operator- (const Vector4& vec);
		
		friend Vector4 operator+ (const Vector4& lhs, const Vector4& rhs);
		friend Vector4 operator- (const Vector4& lhs, const Vector4& rhs);
		friend Vector4 operator* (const Vector4& lhs, const Vector4& rhs);
		friend Vector4 operator/ (const Vector4& lhs, const Vector4& rhs);
		
		void operator+= (const Vector4& rhs);
		void operator-= (const Vector4& rhs);
		void operator*= (const Vector4& rhs);
		void operator/= (const Vector4& rhs);
		
		friend Vector4 operator* (const Vector4& lhs, float rhs);
		friend Vector4 operator* (float lhs, const Vector4& rhs);
		friend Vector4 operator/ (const Vector4& lhs, float rhs);
		friend Vector4 operator/ (float lhs, const Vector4& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Overloads accepting r-value refs.
		// Arithmetic
		friend Vector4 operator- (Vector4&& vec);
		
		friend Vector4 operator+ (const Vector4& lhs, Vector4&& rhs);
		friend Vector4 operator- (const Vector4& lhs, Vector4&& rhs);
		friend Vector4 operator* (const Vector4& lhs, Vector4&& rhs);
		friend Vector4 operator/ (const Vector4& lhs, Vector4&& rhs);
		
		friend Vector4 operator* (Vector4&& lhs, float rhs);
		friend Vector4 operator* (float lhs, Vector4&& rhs);
		friend Vector4 operator/ (Vector4&& lhs, float rhs);
		friend Vector4 operator/ (float lhs, Vector4&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector4& vec);
		
		// Constants
		static const Vector4 INVALID;
		static const Vector4 ZERO;
		static const Vector4 ONES;
	};
}

#endif
