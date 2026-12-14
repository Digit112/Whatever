#ifndef WE_GEO_POINT3F
#define WE_GEO_POINT3F

#include <cmath>

namespace we::geo {
	class Point3 {
	public:
		float x;
		float y;
		float z;

		Point3();
		Point3(float x, float y, float z);

		explicit Point3(const Vector3& vec);

		/// Returns the vector from another point to this point.
		Vector3 from(const Point3& source) const;
		/// Returns the vector from this point to another point.
		Vector3 to(const Point3& destination) const;

                void translate(Vector3);
                void scale(Vector3);
                void rotate(Quaternion);

                Point3 translated(Vector3);
                Point3 scaled(Vector3);
                Point3 rotated(Quaternion);

		/// Rotate around the axis by theta radians. Axis must be normalized!
		/// Point your right thumb in the direction of the axis and your fingers curl in the direction of the rotation.
		void rotate(const Vector3& axis, float theta);

		/// Returns this point but rotated theta degress counter-clockwise.
		Point3 rotated(const Vector3& axis, float theta) const&;
		Point3 rotated(const Vector3& axis, float theta) &&;

		/// Returns the distance between two points.
		friend float distance(const Point3& lhs, const Point3& rhs);

		/// Linearly interpolate between two points.
		friend Point3 lerp(const Point3& lhs, const Point3& rhs, float t);

		/// Linearly interpolate between three points.
		/// Provide three points and the weights of each.
		friend Point3 lerp(const Point3& a, const Point3& b, const Point3& c, float ta, float tb, float tc);

		/// Round each coordinate down.
		void floor();

		/// Round each coordinate up.
		void ceil();

		/// Round each coordinate to the nearest integer.
		void round();

		// Operators accepting l-values.
		// Comparison
		friend bool operator== (const Point3& lhs, const Point3& rhs);
		friend bool operator!= (const Point3& lhs, const Point3& rhs);

		friend bool approx_equal(const Point3& lhs, const Point3& rhs, float epsilon);

		// Arithmetic
		friend Point3 operator- (const Point3& rhs); // TODO: Implement for Point2 and Point4

		friend Vector3 operator- (const Point3& lhs, const Point3& rhs);

		// Translation
		friend Point3 operator+ (const Point3& lhs, const Vector3& rhs);
		friend Point3 operator+ (const Vector3& lhs, const Point3& rhs);

		friend Point3 operator- (const Point3& lhs, const Vector3& rhs);
		friend Point3 operator- (const Vector3& lhs, const Point3& rhs);

		// Scaling
		friend Point3 operator* (const Point3& lhs, const Vector3& rhs);
		friend Point3 operator* (const Vector3& lhs, const Point3& rhs);

		friend Point3 operator/ (const Point3& lhs, const Vector3& rhs);
		friend Point3 operator/ (const Vector3& lhs, const Point3& rhs);

		friend Point3 operator* (const Point3& lhs, float rhs);
		friend Point3 operator* (float lhs, const Point3& rhs);

		friend Point3 operator/ (const Point3& lhs, float rhs);
		friend Point3 operator/ (float lhs, const Point3& rhs);

		// Combination arithmetic TODO: Implement on Point2 and Point4 as well.
		void operator+= (const Vector3& rhs);
		void operator-= (const Vector3& rhs);
		void operator*= (const Vector3& rhs);
		void operator/= (const Vector3& rhs);

		// Swizzling
		Point2 xy(); Point2 xz(); Point2 yz();
		Point2 yx(); Point2 zx(); Point2 zy();

		// Strings.
		/// Obtain string representation.
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Point3& vec);

		static const Point3 INVALID;
		static const Point3 ZERO;
		static const Point3 ONES;
	};
}

#endif
