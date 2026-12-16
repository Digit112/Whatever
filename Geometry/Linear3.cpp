
namespace we::geo {
	Linear3::Linear3() : Linear3(Linear3::INVALID) {}
	
	Linear3::Linear3(const std::array<float, 9>& d)
		: Linear3(d, ROW_MAJOR) {}
	
	Linear3::Linear3(const std::array<float, 9>& d, RowMajor) : data{}  {
		for (int i = 0; i < 9; i++) data[(i%3)*3 + (i/3)] = d[i];
	}
	
	Linear3::Linear3(const std::array<float, 9>& d, ColMajor) : data{}  {
		for (int i = 0; i < 9; i++) data[i] = d[i];
	}
	
	Linear3::Linear3(const Quaternion& r)
		: Linear3({
		1 - 2*r.y*r.y - 2*r.z*r.z,     2*r.x*r.y - 2*r.z*r.w,     2*r.x*r.z + 2*r.y*r.w,
		    2*r.x*r.y + 2*r.z*r.w, 1 - 2*r.x*r.x - 2*r.z*r.z,     2*r.y*r.z - 2*r.x*r.w,
			2*r.x*r.z - 2*r.y*r.w,     2*r.y*r.z + 2*r.x*r.w, 1 - 2*r.x*r.x - 2*r.y*r.y
	}) {}
	
	Linear3::Linear3(const Vector3& x, const Vector3& y, const Vector3& z)
		: Linear3({
			x.x, y.x, z.x,
			x.y, y.y, z.y,
			x.z, y.z, z.z
		}) {}
	
	// ---- Accessors and component vector operations. ---- //
	
	Vector3& Linear3::x()
	{ return *std::start_lifetime_as<Vector3>(data+0); }
	
	const Vector3& Linear3::x() const
	{ return *std::start_lifetime_as<Vector3>(data+0); }
	
	Vector3& Linear3::y()
	{ return *std::start_lifetime_as<Vector3>(data+3); }
	
	const Vector3& Linear3::y() const
	{ return *std::start_lifetime_as<Vector3>(data+3); }
	
	Vector3& Linear3::z()
	{ return *std::start_lifetime_as<Vector3>(data+6); }
	
	const Vector3& Linear3::z() const
	{ return *std::start_lifetime_as<Vector3>(data+6); }
	
	// ---- Matrix Ops ---- //
	
	void Linear3::scale(Vector3 vec) {
		at(0, 0) *= vec.x; at(0, 1) *= vec.x; at(0, 2) *= vec.x;
		at(1, 0) *= vec.y; at(1, 1) *= vec.y; at(1, 2) *= vec.y;
		at(2, 0) *= vec.z; at(2, 1) *= vec.z; at(2, 2) *= vec.z;
	}
	
	void Linear3::rotate(Quaternion quat)
	{ *this = Linear3(quat) * *this; }
	
	Linear3 Linear3::transposed() const {
		return Linear3(std::to_array(data), ROW_MAJOR);
	}
	
	void Linear3::transpose() {
		std::swap(data[1], data[3]);
		std::swap(data[2], data[6]);
		std::swap(data[5], data[7]);
	}
	
	float Linear3::determinant() const {
		return dot(x(), cross(y(), z()));
	}
	
	Linear3 Linear3::inverted() const {
		Vector3 row1 = cross(y(), z());
		float inv_det = 1.0f / dot(x(), row1);
		
		row1 *= inv_det;
		Vector3 row2 = cross(z(), x()) * inv_det;
		Vector3 row3 = cross(x(), y()) * inv_det;

		//std::cout << inv_det << std::endl;
		//std::cout << x() << ", " << y() << ", " << z() << std::endl;
		//std::cout << row1 << ", " << row2 << ", " << row3 << std::endl;
		
		return Linear3({
			row1.x, row1.y, row1.z,
			row2.x, row2.y, row2.z,
			row3.x, row3.y, row3.z
		});
	}

	Linear3 Linear3::orthogonalized() const& {
		Linear3 copy(*this);
		copy.orthogonalize();
		return copy;
	}

	Linear3 Linear3::orthogonalized() && {
		orthogonalize();
		return *this;
	}

	Linear3 Linear3::normalized() const& {
		Linear3 copy(*this);
		copy.normalize();
		return copy;
	}

	Linear3 Linear3::normalized() && {
		normalize();
		return *this;
	}

	Linear3 Linear3::orthonormalized() const& {
		Linear3 copy(*this);
		copy.orthonormalize();
		return copy;
	}

	Linear3 Linear3::orthonormalized() && {
		orthonormalize();
		return *this;
	}
	
	void Linear3::orthogonalize() {
		x() = x() - dot(x(), z()) * z() / z().sqr_mag();
		y() = y() - dot(y(), z()) * z() / z().sqr_mag();
		y() = y() - dot(y(), x()) * x() / x().sqr_mag();
	}
	
	void Linear3::normalize() {
		x().normalize();
		y().normalize();
		z().normalize();
	}
	
	void Linear3::orthonormalize() {
		(*this).orthogonalize();
		(*this).normalize();
	}

	bool Linear3::is_orthogonal(float epsilon) const {
		return std::abs(dot(x(), y())) < epsilon && std::abs(dot(y(), z())) < epsilon && std::abs(dot(x(), z())) < epsilon;
	}
	
	bool Linear3::is_orthonormal(float epsilon) const {
		bool has_unit_vecs = std::abs(x().sqr_mag() - 1) < epsilon && std::abs(y().sqr_mag() - 1) < epsilon && std::abs(z().sqr_mag() - 1) < epsilon;
		return is_orthogonal(epsilon) && has_unit_vecs;
	}
	
	// Indexing
	float& Linear3::operator[] (int row, int col) {
		assert_valid_identifiers(row, col);
		
		return data[col*3 + row];
	}
	
	float Linear3::operator[] (int row, int col) const {
		assert_valid_identifiers(row, col);
		
		return data[col*3 + row];
	}
	
	float& Linear3::at(int row, int col) { return (*this)[row, col]; }
	float Linear3::at(int row, int col) const { return (*this)[row, col]; }
	
	// Comparison
	bool operator== (const Linear3& lhs, const Linear3& rhs) {
		for (int i = 0; i < 9; i++)
			if (lhs.data[i] != rhs.data[i]) return false;
		
		return true;
	}
	
	bool operator!= (const Linear3& lhs, const Linear3& rhs)
	{ return !(lhs == rhs); }
	
	bool approx_equal(const Linear3& lhs, const Linear3& rhs, float epsilon) {
		Linear3 diff = lhs - rhs;
		
		float largest_element = 0;
		for (int i = 0; i < 9; i++)
			if (std::abs(diff.data[i]) > largest_element) largest_element = diff.data[i];

		if (largest_element == 0) return true; // Items are exactly equal.
		
		diff /= largest_element;
		
		float sqr_magnitude = 0;
		for (int i = 0; i < 9; i++)
			sqr_magnitude += diff.data[i]*diff.data[i];
		
		return std::sqrt(sqr_magnitude) < epsilon / largest_element;
	}
	
	// Arithmetic
	// Addition and Subtraction
	Linear3 operator+ (const Linear3& lhs, const Linear3& rhs) {
		return Linear3({
			lhs.data[0] + rhs.data[0], lhs.data[3] + rhs.data[3], lhs.data[6] + rhs.data[6],
			lhs.data[1] + rhs.data[1], lhs.data[4] + rhs.data[4], lhs.data[7] + rhs.data[7],
			lhs.data[2] + rhs.data[2], lhs.data[5] + rhs.data[5], lhs.data[8] + rhs.data[8]
		});
	}
	
	Linear3 operator- (const Linear3& lhs, const Linear3& rhs) {
		return Linear3({
			lhs.data[0] - rhs.data[0], lhs.data[3] - rhs.data[3], lhs.data[6] - rhs.data[6],
			lhs.data[1] - rhs.data[1], lhs.data[4] - rhs.data[4], lhs.data[7] - rhs.data[7],
			lhs.data[2] - rhs.data[2], lhs.data[5] - rhs.data[5], lhs.data[8] - rhs.data[8]
		});
	}
	
	// Multiplication
	Linear3 operator* (const Linear3& lhs, const Linear3& rhs) {
		Linear3 result(Linear3::ZEROS);
		for (int row = 0; row < 3; row++) {
			for (int col = 0; col < 3; col++) {
				for (int k = 0; k < 3; k++) {
					result[row, col] += lhs[row, k] * rhs[k, col];
				}
			}
		}
		
		return result;
	}
	
	Vector3 operator* (const Linear3& lhs, const Vector3& rhs) {
		return Vector3(
			lhs[0, 0] * rhs.x + lhs[0, 1] * rhs.y + lhs[0, 2] * rhs.z,
			lhs[1, 0] * rhs.x + lhs[1, 1] * rhs.y + lhs[1, 2] * rhs.z,
			lhs[2, 0] * rhs.x + lhs[2, 1] * rhs.y + lhs[2, 2] * rhs.z
		);
	}
	
	Point3 operator* (const Linear3& lhs, const Point3& rhs)
	{ return (Point3) (lhs * (Vector3) rhs); }
	
	// Scalar arithmetic.
	Linear3 operator* (const Linear3& lhs, float rhs)
	{ return std::move(Linear3(lhs)) * rhs; }
	
	Linear3 operator* (float lhs, const Linear3& rhs)
	{ return lhs * std::move(Linear3(rhs)); }
	
	Linear3 operator/ (const Linear3& lhs, float rhs)
	{ return std::move(Linear3(lhs)) / rhs; }
	
	Linear3 operator/ (float lhs, const Linear3& rhs)
	{ return lhs / std::move(Linear3(rhs)); }
	
	void Linear3::operator*= (float rhs)
	{ *this = *this * rhs; }
	
	void Linear3::operator/= (float rhs)
	{ *this = *this / rhs; }
	
	// Scalar arithmetic r-value variants
	Linear3 operator* (Linear3&& lhs, float rhs) {
		for (int i = 0; i < 9; i++)
			lhs.data[i] = lhs.data[i] * rhs;
		
		return lhs;
	}
	
	Linear3 operator* (float lhs, Linear3&& rhs) {
		for (int i = 0; i < 9; i++)
			rhs.data[i] = lhs * rhs.data[i];
		
		return rhs;
	}
	
	Linear3 operator/ (Linear3&& lhs, float rhs) {
		for (int i = 0; i < 9; i++)
			lhs.data[i] = lhs.data[i] / rhs;
		
		return lhs;
	}
	
	Linear3 operator/ (float lhs, Linear3&& rhs) {
		for (int i = 0; i < 9; i++)
			rhs.data[i] = lhs / rhs.data[i];
		
		return rhs;
	}
	
	// String
	std::string Linear3::str() const {
		return std::format("\n[{:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}]\n",
			data[0], data[3], data[6],
			data[1], data[4], data[7],
			data[2], data[5], data[8]
		);
	}
	
	std::ostream& operator<< (std::ostream& os, const Linear3& linear) {
		return os << linear.str();
	}
	
	// ---- Consts ---- //
	
	const Linear3 Linear3::IDENTITY({
		1, 0, 0,
		0, 1, 0,
		0, 0, 1
	});
	
	const Linear3 Linear3::ZEROS({
		0, 0, 0,
		0, 0, 0,
		0, 0, 0
	});
	
	const Linear3 Linear3::INVALID({
		NAN, NAN, NAN,
		NAN, NAN, NAN,
		NAN, NAN, NAN
	});
	
	void Linear3::assert_valid_identifiers(int row, int col) {
		assert(row == 0 || row == 1 || row == 2);
		assert(col == 0 || col == 1 || col == 2);
	}
}
