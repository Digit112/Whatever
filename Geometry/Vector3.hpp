#ifndef WE_GEO_VECTOR3F
#define WE_GEO_VECTOR3F

#include <cmath>
#include <format>
#include <iostream>
#include <string>

namespace we::geo {
	/// A difference between two locations in 3D space, single-precision. Facilitates vector arithmetic.
	/// Note the arithmetic overloads use element-wise math (i.e. the multiply and division operators scale the vector).
	class Vector3 {
	public:
		float x;
		float y;
		float z;
		
		Vector3();
		Vector3(float x, float y, float z);
		
		explicit Vector3(const Point3& vec);
		
		// Vector Ops (non-operator overloads)
		void translate(Vector3);
		void scale(Vector3);
		void rotate(Quaternion);
		
		Vector3 translated(Vector3);
		Vector3 scaled(Vector3);
		Vector3 rotated(Quaternion);
		
		float sqr_mag() const;
		float mag() const;
		
		/// Scales this vector to length 1. If the vector has lenght 0, does nothing.
		void normalize();
		
		friend float dot(const Vector3& lhs, const Vector3& rhs);
		friend Vector3 cross(const Vector3& lhs, const Vector3& rhs);
		
		/// Returns the angle between two vectors from 0 to pi.
		friend float angle_between(const Vector3& lhs, const Vector3& rhs);
		
		Vector3 normalized() const&;
		friend Vector3 fabs(const Vector3& vec);
		
		// Vector Ops (non-operator overloads) accepting an r-value ref.
		friend Vector3 cross(const Vector3& lhs, Vector3&& rhs);
		Vector3 normalized() &&;
		friend Vector3 fabs(Vector3&& vec);
		
		friend Vector3 lerp(const Vector3& lhs, const Vector3& rhs, float t);
		
		/// Linearly interpolate between three vectors.
		/// Supply three vectors and the weights of each.
		friend Vector3 lerp(const Vector3& a, const Vector3& b, const Vector3& c, float ta, float tb, float tc);
		
		// Overloads accepting l-value refs.
		// Comparisons
		friend bool operator == (const Vector3& lhs, const Vector3& rhs);
		friend bool operator != (const Vector3& lhs, const Vector3& rhs);
		
		// TODO: Lexicographic comparison
		
		/// Compares a float to magnitude
		/// Note these methods do invoke sqrt() to avoid under/overflow. They're not meant to be performant.
		friend bool operator< (const Vector3& lhs, float rhs);
		friend bool operator> (const Vector3& lhs, float rhs);
		friend bool operator< (float lhs, const Vector3& rhs);
		friend bool operator> (float lhs, const Vector3& rhs);
		
		friend bool operator<= (const Vector3& lhs, float rhs);
		friend bool operator>= (const Vector3& lhs, float rhs);
		friend bool operator<= (float lhs, const Vector3& rhs);
		friend bool operator>= (float lhs, const Vector3& rhs);
		
		friend bool approx_equal(const Vector3& lhs, const Vector3& rhs, float epsilon);
		
		/// Returns true if ANY COMPONENT is NAN.
		friend bool isnan(const Vector3& vec);
		
		// Arithmetic
		friend Vector3 operator- (const Vector3& vec);
		
		friend Vector3 operator+ (const Vector3& lhs, const Vector3& rhs);
		friend Vector3 operator- (const Vector3& lhs, const Vector3& rhs);
		friend Vector3 operator* (const Vector3& lhs, const Vector3& rhs);
		friend Vector3 operator/ (const Vector3& lhs, const Vector3& rhs);
		
		void operator+= (const Vector3& rhs);
		void operator-= (const Vector3& rhs);
		void operator*= (const Vector3& rhs);
		void operator/= (const Vector3& rhs);
		
		friend Vector3 operator* (const Vector3& lhs, float rhs);
		friend Vector3 operator* (float lhs, const Vector3& rhs);
		friend Vector3 operator/ (const Vector3& lhs, float rhs);
		friend Vector3 operator/ (float lhs, const Vector3& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Overloads accepting r-value refs.
		// Arithmetic
		friend Vector3 operator- (Vector3&& vec);
		
		friend Vector3 operator+ (const Vector3& lhs, Vector3&& rhs);
		friend Vector3 operator- (const Vector3& lhs, Vector3&& rhs);
		friend Vector3 operator* (const Vector3& lhs, Vector3&& rhs);
		friend Vector3 operator/ (const Vector3& lhs, Vector3&& rhs);
		
		friend Vector3 operator* (Vector3&& lhs, float rhs);
		friend Vector3 operator* (float lhs, Vector3&& rhs);
		friend Vector3 operator/ (Vector3&& lhs, float rhs);
		friend Vector3 operator/ (float lhs, Vector3&& rhs);
		
		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Vector3& vec);
		
		// Constants
		static const Vector3 RIGHT;
		static const Vector3 LEFT;
		static const Vector3 FORWARD;
		static const Vector3 BACKWARD;
		static const Vector3 UP;
		static const Vector3 DOWN;
		
		static const Vector3 INVALID;
		static const Vector3 ZERO;
		static const Vector3 ONES;
	};
}

#endif