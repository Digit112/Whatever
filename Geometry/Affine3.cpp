
namespace we::geo {
	Affine3::Affine3() : Affine3(Affine3::INVALID) {}
	
	Affine3::Affine3(const std::array<float, 12> d)
		: Affine3(d, ROW_MAJOR) {}
	
	Affine3::Affine3(const std::array<float, 12> d, RowMajor) {
		for (int i = 0; i < 12; i++) data[(i%4)*3 + (i/4)] = d[i];
	}
	
	Affine3::Affine3(const std::array<float, 12> d, ColMajor) {
		for (int i = 0; i < 12; i++) data[i] = d[i];
	}
	
	Affine3::Affine3(const Linear3& basis) : Affine3({
		basis.data[0], basis.data[3], basis.data[6], 0,
		basis.data[1], basis.data[4], basis.data[7], 0,
		basis.data[2], basis.data[5], basis.data[8], 0
	}) {}
	
	Affine3::Affine3(const Linear3& basis, const Vector3& offset) : Affine3({
		basis.data[0], basis.data[3], basis.data[6], offset.x,
		basis.data[1], basis.data[4], basis.data[7], offset.y,
		basis.data[2], basis.data[5], basis.data[8], offset.z
	}) {}
	
	Affine3::Affine3(const Vector3& x, const Vector3& y, const Vector3& z, const Vector3& offset)
		: Affine3({
			x.x, y.x, z.x, offset.x,
			x.y, y.y, z.y, offset.y,
			x.z, y.z, z.z, offset.z
		}) {}
	
	Affine3::Affine3(const Quaternion& r)
		: Affine3({
		1 - 2*r.y*r.y - 2*r.z*r.z,     2*r.x*r.y - 2*r.z*r.w,     2*r.x*r.z + 2*r.y*r.w,     0,
		    2*r.x*r.y + 2*r.z*r.w, 1 - 2*r.x*r.x - 2*r.z*r.z,     2*r.y*r.z - 2*r.x*r.w,     0,
			2*r.x*r.z - 2*r.y*r.w,     2*r.y*r.z + 2*r.x*r.w, 1 - 2*r.x*r.x - 2*r.y*r.y,     0
	}) {}
	
	Affine3::Affine3(
		const Vector3& trn,
		const Quaternion& rot,
		const Vector3& sca,
		const Vector3& she
	) : Affine3(Affine3::IDENTITY) {
		Affine3 T({
			1, 0, 0, trn.x,
			0, 1, 0, trn.y,
			0, 0, 1, trn.z
		});
		
		Affine3 R(rot);
		
		Affine3 S({
			sca.x, 0,     0,     0,
			0,     sca.y, 0,     0,
			0,     0,     sca.z, 0
		});
		
		Affine3 K({
			1,     she.x, she.y, 0,
			0,     1,     she.z, 0,
			0,     0,     1,     0
		});
		
		*this = T * R * S * K;
	}
	
	bool isnan(const Affine3& transform) {
		for (int i = 0; i < 12; i++)
			if (std::isnan(transform.data[i])) return true;
		
		return false;
	}
	
	// ---- Basis & Component accessors ---- //
	
	Linear3& Affine3::basis()
	{ return *std::start_lifetime_as_array<Linear3>(data+0, 1); }
	
	const Linear3& Affine3::basis() const
	{ return *std::start_lifetime_as_array<Linear3>(data+0, 1); }
	
	Vector3& Affine3::offset()
	{ return *std::start_lifetime_as_array<Vector3>(data+9, 1); }
	
	const Vector3& Affine3::offset() const
	{ return *std::start_lifetime_as_array<Vector3>(data+9, 1); }
	
	Vector3& Affine3::x()
	{ return *std::start_lifetime_as_array<Vector3>(data+0, 1); }
	
	const Vector3& Affine3::x() const
	{ return *std::start_lifetime_as_array<Vector3>(data+0, 1); }
	
	Vector3& Affine3::y()
	{ return *std::start_lifetime_as_array<Vector3>(data+3, 1); }
	
	const Vector3& Affine3::y() const
	{ return *std::start_lifetime_as_array<Vector3>(data+3, 1); }
	
	Vector3& Affine3::z()
	{ return *std::start_lifetime_as_array<Vector3>(data+6, 1); }
	
	const Vector3& Affine3::z() const
	{ return *std::start_lifetime_as_array<Vector3>(data+6, 1); }
		
	// ---- Actual matrix ops ---- //
	
	void Affine3::translate(Vector3 vec)
	{ offset() += vec; }
	
	void Affine3::scale(Vector3 vec) {
		basis().scale(vec);
		offset() *= vec;
	}
	
	void Affine3::rotate(Quaternion quat) {
		basis().rotate(quat);
		offset().rotate(quat);
	}
	
	Affine3 Affine3::inverted() const {
		Linear3 inv_basis = basis().inverted();
		return Affine3(inv_basis, inv_basis * -offset());
	}
	
	// Indexing
	float& Affine3::operator[] (int row, int col) {
		assert_valid_identifiers(row, col);
		
		return data[col*3 + row];
	}
	
	float Affine3::operator[] (int row, int col) const {
		assert_valid_identifiers(row, col);
		
		return data[col*3 + row];
	}
	
	float& Affine3::at(int row, int col) { return (*this)[row, col]; }
	float Affine3::at(int row, int col) const { return (*this)[row, col]; }
	
	// Comparison
	bool operator== (const Affine3& lhs, const Affine3& rhs) {
		for (int i = 0; i < 12; i++)
			if (lhs.data[i] != rhs.data[i]) return false;
		
		return true;
	}
	
	bool operator!= (const Affine3& lhs, const Affine3& rhs)
	{ return !(lhs == rhs); }
	
	bool approx_equal(const Affine3& lhs, const Affine3& rhs, float epsilon) {
		Affine3 diff = lhs - rhs;
		
		float largest_element = 0;
		for (int i = 0; i < 12; i++)
			if (diff.data[i] > largest_element) largest_element = diff.data[i];

		if (largest_element == 0) return true; // Items are exactly equal.
		
		diff /= largest_element;
		
		float sqr_magnitude = 0;
		for (int i = 0; i < 12; i++)
			sqr_magnitude += diff.data[i]*diff.data[i];
		
		return std::sqrt(sqr_magnitude) < epsilon / largest_element;
	}
	
	// Arithmetic
	// Addition and Subtraction
	Affine3 operator+ (const Affine3& lhs, const Affine3& rhs) {
		return Affine3({
			lhs.data[0] + rhs.data[0], lhs.data[3] + rhs.data[3], lhs.data[6] + rhs.data[6], lhs.data[9]  + rhs.data[9],
			lhs.data[1] + rhs.data[1], lhs.data[4] + rhs.data[4], lhs.data[7] + rhs.data[7], lhs.data[10] + rhs.data[10],
			lhs.data[2] + rhs.data[2], lhs.data[5] + rhs.data[5], lhs.data[8] + rhs.data[8], lhs.data[11] + rhs.data[11]
		});
	}
	
	Affine3 operator- (const Affine3& lhs, const Affine3& rhs) {
		return Affine3({
			lhs.data[0] - rhs.data[0], lhs.data[3] - rhs.data[3], lhs.data[6] - rhs.data[6], lhs.data[9]  - rhs.data[9],
			lhs.data[1] - rhs.data[1], lhs.data[4] - rhs.data[4], lhs.data[7] - rhs.data[7], lhs.data[10] - rhs.data[10],
			lhs.data[2] - rhs.data[2], lhs.data[5] - rhs.data[5], lhs.data[8] - rhs.data[8], lhs.data[11] - rhs.data[11]
		});
	}
	
	// Multiplication
	Affine3 operator* (const Affine3& lhs, const Affine3& rhs) {
		Affine3 result(Affine3::ZEROS);
		for (int row = 0; row < 3; row++) {
			for (int col = 0; col < 4; col++) {
				for (int k = 0; k < 3; k++) {
					result[row, col] += lhs[row, k] * rhs[k, col];
				}
			}
			
			result[row, 3] += lhs[row, 3];
		}
		
		return result;
	}
	
	Vector3 operator* (const Affine3& lhs, const Vector3& rhs) {
		return Vector3(
			lhs[0, 0] * rhs.x + lhs[0, 1] * rhs.y + lhs[0, 2] * rhs.z + lhs[0, 3],
			lhs[1, 0] * rhs.x + lhs[1, 1] * rhs.y + lhs[1, 2] * rhs.z + lhs[1, 3],
			lhs[2, 0] * rhs.x + lhs[2, 1] * rhs.y + lhs[2, 2] * rhs.z + lhs[2, 3]
		);
	}
	
	Point3 operator* (const Affine3& lhs, const Point3& rhs)
	{ return (Point3) (lhs * (Vector3) rhs); }
	
	// Scalar arithmetic.
	Affine3 operator* (const Affine3& lhs, float rhs)
	{ return std::move(Affine3(lhs)) * rhs; }
	
	Affine3 operator* (float lhs, const Affine3& rhs)
	{ return lhs * std::move(Affine3(rhs)); }
	
	Affine3 operator/ (const Affine3& lhs, float rhs)
	{ return std::move(Affine3(lhs)) / rhs; }
	
	Affine3 operator/ (float lhs, const Affine3& rhs)
	{ return lhs / std::move(Affine3(rhs)); }
	
	void Affine3::operator*= (float rhs)
	{ *this = *this * rhs; }
	
	void Affine3::operator/= (float rhs)
	{ *this = *this / rhs; }
	
	// Scalar arithmetic r-value variants
	Affine3 operator* (Affine3&& lhs, float rhs) {
		for (int i = 0; i < 12; i++)
			lhs.data[i] = lhs.data[i] * rhs;
		
		return lhs;
	}
	
	Affine3 operator* (float lhs, Affine3&& rhs) {
		for (int i = 0; i < 12; i++)
			rhs.data[i] = lhs * rhs.data[i];
		
		return rhs;
	}
	
	Affine3 operator/ (Affine3&& lhs, float rhs) {
		for (int i = 0; i < 12; i++)
			lhs.data[i] = lhs.data[i] / rhs;
		
		return lhs;
	}
	
	Affine3 operator/ (float lhs, Affine3&& rhs) {
		for (int i = 0; i < 12; i++)
			rhs.data[i] = lhs / rhs.data[i];
		
		return rhs;
	}
	
	// String
	std::string Affine3::str() const {
		return std::format("\n[{:.2f}, {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}, {:.2f}]\n",
			data[0], data[3], data[6], data[9],
			data[1], data[4], data[7], data[10],
			data[2], data[5], data[8], data[11]
		);
	}
	
	std::ostream& operator<< (std::ostream& os, const Affine3& affine) {
		return os << affine.str();
	}
	
	// ---- Consts ---- //
	
	const Affine3 Affine3::IDENTITY({
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0
	});
	
	const Affine3 Affine3::ZEROS({
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0
	});
	
	const Affine3 Affine3::INVALID({
		NAN, NAN, NAN, NAN,
		NAN, NAN, NAN, NAN,
		NAN, NAN, NAN, NAN
	});
	
	void Affine3::assert_valid_identifiers(int row, int col) {
		assert(row == 0 || row == 1 || row == 2);
		assert(col == 0 || col == 1 || col == 2 || col == 3);
	}
}