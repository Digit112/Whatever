#ifndef WE_GEO_VECTOR3F
#define WE_GEO_VECTOR3F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 3D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector3f {
	public:
		float x;
		float y;
		float z;
		
		Vector3f();
		Vector3f(float x, float y, float z);
		
		explicit Vector3f(const Point3f& vec);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		// Vector Ops (non-operator overloads)
		friend float dot(const Vector3f& lhs, const Vector3f& rhs);
		friend Vector3f cross(const Vector3f& lhs, const Vector3f& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector3f& lhs, const Vector3f& rhs);
		
		Vector3f normalized() const&;
		friend Vector3f fabs(const Vector3f& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		friend Vector3f cross(const Vector3f& lhs, Vector3f&& rhs);
		Vector3f normalized() &&;
		friend Vector3f fabs(Vector3f&& vec);
		
		// Overloads accepting l-value refs.
		// Comparisons
		friend bool operator == (const Vector3f& lhs, const Vector3f& rhs);
		friend bool operator != (const Vector3f& lhs, const Vector3f& rhs);
		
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
		friend bool isnan(const Vector3f& vec);
		
		// Arithmetic
		friend Vector3f operator- (const Vector3f& vec);
		
		friend Vector3f operator+ (const Vector3f& lhs, const Vector3f& rhs);
		friend Vector3f operator- (const Vector3f& lhs, const Vector3f& rhs);
		friend Vector3f operator* (const Vector3f& lhs, const Vector3f& rhs);
		friend Vector3f operator/ (const Vector3f& lhs, const Vector3f& rhs);
		
		void operator+= (const Vector3f& rhs);
		void operator-= (const Vector3f& rhs);
		void operator*= (const Vector3f& rhs);
		void operator/= (const Vector3f& rhs);
		
		friend Vector3f operator* (const Vector3f& lhs, float rhs);
		friend Vector3f operator* (float lhs, const Vector3f& rhs);
		friend Vector3f operator/ (const Vector3f& lhs, float rhs);
		friend Vector3f operator/ (float lhs, const Vector3f& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Overloads accepting r-value refs.
		// Arithmetic
		friend Vector3f operator- (Vector3f&& vec);
		
		friend Vector3f operator+ (const Vector3f& lhs, Vector3f&& rhs);
		friend Vector3f operator- (const Vector3f& lhs, Vector3f&& rhs);
		friend Vector3f operator* (const Vector3f& lhs, Vector3f&& rhs);
		friend Vector3f operator/ (const Vector3f& lhs, Vector3f&& rhs);
		
		friend Vector3f operator* (Vector3f&& lhs, float rhs);
		friend Vector3f operator* (float lhs, Vector3f&& rhs);
		friend Vector3f operator/ (Vector3f&& lhs, float rhs);
		friend Vector3f operator/ (float lhs, Vector3f&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector3f& vec);
		
		// Constants
		static const Vector3f RIGHT;
		static const Vector3f LEFT;
		static const Vector3f FORWARD;
		static const Vector3f BACKWARD;
		static const Vector3f UP;
		static const Vector3f DOWN;
		
		static const Vector3f INVALID;
		static const Vector3f ZERO;
	};
}

#endif