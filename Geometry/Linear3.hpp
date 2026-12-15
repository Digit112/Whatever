#ifndef WE_GEO_LINEAR3
#define WE_GEO_LINEAR3

#include <array>
#include <cassert>

namespace we::geo {
	/// A 3x3 matrix of floats.
	/// Represents 3D linear transformation.
	/// Column-first. Index as my_affine3[row, col].
	class Linear3 {
	public:
		float data[9];
		
		Linear3();
		
		/// Construct from raw triplets of floats.
		/// Specify the order of your data by passing ROW_MAJOR or COL_MAJOR. The default is COL_MAJOR, and do remember that this library uses column vectors.
		Linear3(const std::array<float, 9>& data);
		
		Linear3(const std::array<float, 9>& data, RowMajor);
		Linear3(const std::array<float, 9>& data, ColMajor);
		
		/// Construction from component vectors.
		Linear3(const Vector3& x, const Vector3& y, const Vector3& z);
		
		/// Rotation Matrix
		Linear3(const Quaternion& rotation);
		
		// ---- Accessors and component vector operations. ---- //
		
		Vector3& x();
		const Vector3& x() const;
		
		Vector3& y();
		const Vector3& y() const;
		
		Vector3& z();
		const Vector3& z() const;
		
		// ---- Matrix Ops ---- //
		
		void translate(Vector3);
		void scale(Vector3);
		void rotate(Quaternion);
		
		/// Return a transposed copy of this matrix.
		Linear3 transposed() const;
		
		/// In-place transposition.
		void transpose();
		
		/// Returns the determinant of this linear transformation.
		/// Returns the volume of the parallelepiped formed by the x, y, and z axes.
		float determinant() const;
		
		/// Returns the inverse of this matrix.
		/// If the matrix is non-invertable, returns Linear3::INVALID.
		Linear3 inverted() const;
		
		/// Returns a pure rotation + scale matrix by applying Gram-Schmidt process.
		/// Does not normalize the result.
		/// Preserves the z column but not necessarily x or y.
		Linear3 orthogonalized() const;
		Linear3 orthogonalized() &&;
		
		/// Returns a copy of this matrix with each column vector normalized.
		Linear3 normalized() const;
		Linear3 normalized() &&;
		
		/// Returns a pure rotation matrix by applying Gram-Schmidt orthonormalization to this matrix.
		/// Preserves the z column vector direction but not necessarily x or y.
		Linear3 orthonormalized() const;
		Linear3 orthonormalized() &&;
		
		/// Applies the Gram-Schmidt process to ensure all column vectors are at right-angles.
		/// Does not normalize the resulting vectors.
		void orthogonalize();
		
		/// Normalizes the column vectors of this matrix.
		void normalize();
		
		/// Converts this matrix to a pure rotation matrix using the Gram-Schmidt process and normalizing the result.
		/// Preserves the z column vector direction but not necessarily x or y.
		void orthonormalize();
		
		/// Returns true if the matrix's upper-left 3x3 linear matrix is orthogonal.
		/// Ensures the column vectors are orthagonal (90 degrees apart) by checking the dot product of each pair of vectors is 0 within the given margin for error.
		/// This is not the same as being orthonormal, which is a stronger requirement.
		/// Epsilon should be raised for very large vectors.
		bool is_orthogonal(float epsilon = 0.0001) const;
		
		/// Returns true if the matrix's upper-left 3x3 linear matrix is orthonormal.
		/// Ensures the column vectors are orthagonal and of unit length.
		bool is_orthonormal(float epsilon = 0.0001) const;
		
		// ---- Matrix Operator Overloads ---- //
		
		// Indexing operator overlaods
		float& operator[] (int row, int col);
		float operator[] (int row, int col) const;
		
		// Indexing alternative
		float& at(int row, int col);
		float at(int row, int col) const;
		
		// Comparison
		friend bool operator== (const Linear3& lhs, const Linear3& rhs);
		friend bool operator!= (const Linear3& lhs, const Linear3& rhs);
		
		friend bool approx_equal(const Linear3& lhs, const Linear3& rhs, float epsilon);
		
		// Arithmetic
		// Addition and Subtraction.
		friend Linear3 operator+ (const Linear3& lhs, const Linear3& rhs);
		friend Linear3 operator- (const Linear3& lhs, const Linear3& rhs);
		
		// Matrix multiplication.
		friend Linear3 operator* (const Linear3& lhs, const Linear3& rhs);
		
		friend Vector3 operator* (const Linear3& lhs, const Vector3& rhs);
		friend Point3 operator* (const Linear3& lhs, const Point3& rhs);
		
		// Scalar arithmetic.
		friend Linear3 operator* (const Linear3& lhs, float rhs);
		friend Linear3 operator* (float lhs, const Linear3& rhs);
		friend Linear3 operator/ (const Linear3& lhs, float rhs);
		friend Linear3 operator/ (float lhs, const Linear3& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Scalar arithmetic r-value variants.
		friend Linear3 operator* (Linear3&& lhs, float rhs);
		friend Linear3 operator* (float lhs, Linear3&& rhs);
		friend Linear3 operator/ (Linear3&& lhs, float rhs);
		friend Linear3 operator/ (float lhs, Linear3&& rhs);
		
		// String
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Linear3& affine);
		
		static const Linear3 IDENTITY;
		static const Linear3 ZEROS;
		static const Linear3 INVALID;

	private:
		// Asserts the passed id is between 0 and 3.
		// Used to prevent out-of-bounds indexing.
		static void assert_valid_identifiers(int row, int col);
	};
}

#endif
