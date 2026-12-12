#ifndef WE_GEO_PROJECTIVE3
#define WE_GEO_PROJECTIVE3

#include <array>
#include <cassert>

namespace we::geo {
	/// A 4x4 matrix of floats.
	/// Represents 3D affine transformation in addition to projective foreshortening.
	/// Column-first. Index as my_projective3[row, col].
	class Projective3 {
	public:
		float data[16];
		
		Projective3();
		
		/// Construct from raw floats.
		/// Specify the order of your data by passing ROW_MAJOR or COL_MAJOR. The default is COL_MAJOR, and do remember that this library uses column vectors.
		Projective3(const std::array<float, 16>& data);
		
		Projective3(const std::array<float, 16>& data, RowMajor);
		Projective3(const std::array<float, 16>& data, ColMajor);
		
		/// Implcit construction from affine transform.
		Projective3(const Affine3& affine);
		
		/// Compose a projection matrix.
		/// Provide the position of the clipping planes and the edges of the near clipping plane.
		/// They are provided in the order: -X, +X, -Y, +Y, -Z, +Z.
		/// The following must be true for the construction to succeed:
		/// left != right, near != far, top != bottom.
		/// Other than that, the following is usually true but not mandated.
		/// left = -right, bottom = -top, right > 0, top > 0, far > near, near > 0.
		Projective3(float left, float right, float near, float far, float bottom, float top);
		
		/// Returns true if any component is NAN.
		friend bool isnan(const Projective3& transform);
		
		// ---- Actual matrix ops ---- //
		
		/// Calculate the determinant of the upper-left 3x3 linear transformation matrix.
		/// Returns the volume of the parallelepiped formed by the x, y, and z axes.
		float upper_determinant() const;
		
		// Indexing operator overlaods
		float& operator[] (int row, int col);
		float operator[] (int row, int col) const;
		
		// Indexing alternative
		float& at(int row, int col);
		float at(int row, int col) const;
		
		// Comparison
		friend bool operator== (const Projective3& lhs, const Projective3& rhs);
		friend bool operator!= (const Projective3& lhs, const Projective3& rhs);
		
		friend bool approx_equal(const Projective3& lhs, const Projective3& rhs, float epsilon);
		
		// Arithmetic
		// Addition and Subtraction.
		friend Projective3 operator+ (const Projective3& lhs, const Projective3& rhs);
		friend Projective3 operator- (const Projective3& lhs, const Projective3& rhs);
		
		// TODO: Combination arithmetic and r-value variants for addition/subtraction.
		
		// Matrix multiplication. 
		// TODO: Explicit multiplication by affine matrix.
		friend Projective3 operator* (const Projective3& lhs, const Projective3& rhs);
		
		friend Vector4 operator* (const Projective3& lhs, const Vector3& rhs);
		friend Point4 operator* (const Projective3& lhs, const Point3& rhs);
		
		// Scalar arithmetic.
		friend Projective3 operator* (const Projective3& lhs, float rhs);
		friend Projective3 operator* (float lhs, const Projective3& rhs);
		friend Projective3 operator/ (const Projective3& lhs, float rhs);
		friend Projective3 operator/ (float lhs, const Projective3& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Scalar arithmetic r-value variants.
		friend Projective3 operator* (Projective3&& lhs, float rhs);
		friend Projective3 operator* (float lhs, Projective3&& rhs);
		friend Projective3 operator/ (Projective3&& lhs, float rhs);
		friend Projective3 operator/ (float lhs, Projective3&& rhs);
		
		// String
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Projective3& affine);
		
		static const Projective3 IDENTITY;
		static const Projective3 ZEROS;
		static const Projective3 INVALID;

	private:
		// Asserts the passed id is between 0 and 3.
		// Used to prevent out-of-bounds indexing.
		static void assert_valid_identifiers(int row, int col);
	};
}

#endif
