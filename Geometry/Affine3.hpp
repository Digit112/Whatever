#ifndef WE_GEO_AFFINE3
#define WE_GEO_AFFINE3

#include <array>
#include <cassert>

namespace we::geo {
	/// A 3x4 matrix of floats with an implicit fourth row equal to (0, 0, 0, 1).
	/// Represents 3D affine transformation.
	/// Column-first. Index as my_affine3[row, col].
	class Affine3 {
	public:
		float data[12];
		
		Affine3();
		
		/// Construct from raw triplets of floats.
		/// Specify the order of your data by passing ROW_MAJOR or COL_MAJOR. The default is COL_MAJOR, and do remember that this library uses column vectors.
		Affine3(const std::array<float, 12> data);
		
		Affine3(const std::array<float, 12> data, RowMajor);
		Affine3(const std::array<float, 12> data, ColMajor);
		
		/// Implicit conversion from linear.
		Affine3(const Linear3& basis);
		
		/// Construct from basis and offset
		Affine3(const Linear3& basis, const Vector3& offset);
		
		/// Construct from basis vectors plus offset.
		Affine3(const Vector3& x, const Vector3& y, const Vector3& z, const Vector3& offset);
		
		/// Rotation Matrix
		Affine3(const Quaternion& rotation);
		
		/// Complete TRSK composition.
		Affine3(
			const Vector3& translation = Vector3::ZERO,
			const Quaternion& rotation = Quaternion::IDENTITY,
			const Vector3& scale = Vector3::ONES,
			const Vector3& shear = Vector3::ZERO
		);
		
		/// Returns true if any component is NAN.
		friend bool isnan(const Affine3& transform);
		
		// ---- Basis & Component accessors ---- //
		
		const Linear3& basis() const;
		Linear3& basis();
		
		const Vector3& offset() const;
		Vector3& offset();
		
		Vector3& x();
		const Vector3& x() const;
		
		Vector3& y();
		const Vector3& y() const;
		
		Vector3& z();
		const Vector3& z() const;
		
		// ---- Actual matrix ops ---- //
		
		void translate(Vector3);
		void scale(Vector3);
		void rotate(Quaternion);
		
		/// Returns the inverse of this matrix.
		/// Performs no checks on the values, will return INF on.
		Affine3 inverted() const;
		
		// Indexing operator overlaods
		float& operator[] (int row, int col);
		float operator[] (int row, int col) const;
		
		// Indexing alternative
		float& at(int row, int col);
		float at(int row, int col) const;
		
		// Comparison
		friend bool operator== (const Affine3& lhs, const Affine3& rhs);
		friend bool operator!= (const Affine3& lhs, const Affine3& rhs);
		
		friend bool approx_equal(const Affine3& lhs, const Affine3& rhs, float epsilon);
		
		// Arithmetic
		// Addition and Subtraction.
		friend Affine3 operator+ (const Affine3& lhs, const Affine3& rhs);
		friend Affine3 operator- (const Affine3& lhs, const Affine3& rhs);
		
		// Matrix multiplication.
		friend Affine3 operator* (const Affine3& lhs, const Affine3& rhs);
		
		friend Vector3 operator* (const Affine3& lhs, const Vector3& rhs);
		friend Point3 operator* (const Affine3& lhs, const Point3& rhs);
		
		// TODO: Combination multiply with other transforms.
		// TODO: Overloads for multiplication by projective/linear.
		
		// Scalar arithmetic.
		friend Affine3 operator* (const Affine3& lhs, float rhs);
		friend Affine3 operator* (float lhs, const Affine3& rhs);
		friend Affine3 operator/ (const Affine3& lhs, float rhs);
		friend Affine3 operator/ (float lhs, const Affine3& rhs);
		
		void operator*= (float rhs);
		void operator/= (float rhs);
		
		// Scalar arithmetic r-value variants.
		friend Affine3 operator* (Affine3&& lhs, float rhs);
		friend Affine3 operator* (float lhs, Affine3&& rhs);
		friend Affine3 operator/ (Affine3&& lhs, float rhs);
		friend Affine3 operator/ (float lhs, Affine3&& rhs);
		
		// String
		std::string str() const;
		friend std::ostream& operator<< (std::ostream& os, const Affine3& affine);
		
		static const Affine3 IDENTITY;
		static const Affine3 ZEROS;
		static const Affine3 INVALID;

	private:
		// Asserts the passed id is between 0 and 3.
		// Used to prevent out-of-bounds indexing.
		static void assert_valid_identifiers(int row, int col);
	};
}

#endif