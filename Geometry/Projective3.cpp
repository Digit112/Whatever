
namespace we::geo {
	Projective3::Projective3() : Projective3(Projective3::INVALID) {}
	Projective3::Projective3(const std::array<float, 16>& d)
		: Projective3(d, ROW_MAJOR) {}
	
	Projective3::Projective3(const std::array<float, 16>& d, RowMajor) : data{}  {
		for (int i = 0; i < 16; i++) data[(i%4)*4 + (i/4)] = d[i];
	}
	
	Projective3::Projective3(const std::array<float, 16>& d, ColMajor) : data{}  {
		for (int i = 0; i < 16; i++) data[i] = d[i];
	}
	
	Projective3::Projective3(const Affine3& affine) : Projective3({
		affine[0, 0], affine[0, 1], affine[0, 2], affine[0, 3],
		affine[1, 0], affine[1, 1], affine[1, 2], affine[1, 3],
		affine[2, 0], affine[2, 1], affine[2, 2], affine[2, 3],
		0,            0,            0,            1
	}) {}
	
	Projective3::Projective3(float l, float r, float n, float f, float b, float t) : Projective3({
		(2*n) / (r-l), (r+l) / (l-r), 0,             0,
		0,                 n / (n-f), 0,             (f*n) / (f-n),
		0,             (t+b) / (b-t), (2*n) / (t-b), 0,
		0,             1,             0,             0
	}) {
		assert(l != r);
		assert(n != f);
		assert(b != t);
	}
	
	bool isnan(const Projective3& transform) {
		for (int i = 0; i < 16; i++)
			if (std::isnan(transform.data[i])) return true;
		
		return false;
	}
	
	// ---- Actual matrix ops ---- //
	
	// Indexing
	float& Projective3::operator[] (int row, int col) {
		assert_valid_identifiers(row, col);
		
		return data[col*4 + row];
	}
	
	float Projective3::operator[] (int row, int col) const {
		assert_valid_identifiers(row, col);
		
		return data[col*4 + row];
	}
	
	float& Projective3::at(int row, int col) { return (*this)[row, col]; }
	float Projective3::at(int row, int col) const { return (*this)[row, col]; }
	
	// Comparison
	bool operator== (const Projective3& lhs, const Projective3& rhs) {
		for (int i = 0; i < 16; i++)
			if (lhs.data[i] != rhs.data[i]) return false;
		
		return true;
	}
	
	bool operator!= (const Projective3& lhs, const Projective3& rhs)
	{ return !(lhs == rhs); }
		
	bool approx_equal(const Projective3& lhs, const Projective3& rhs, float epsilon) {
		Projective3 diff = lhs - rhs;
		
		float largest_element = 0;
		for (int i = 0; i < 16; i++)
			if (diff.data[i] > largest_element) largest_element = diff.data[i];

		if (largest_element == 0) return true; // Items are exactly equal.
		
		diff /= largest_element;
		
		float sqr_magnitude = 0;
		for (int i = 0; i < 16; i++)
			sqr_magnitude += diff.data[i]*diff.data[i];
		
		return std::sqrt(sqr_magnitude) < epsilon / largest_element;
	}
	
	// Arithmetic
	// Addition and Subtration
	Projective3 operator+ (const Projective3& lhs, const Projective3& rhs) {
		return Projective3({
			lhs.data[0] + rhs.data[0], lhs.data[4] + rhs.data[4], lhs.data[8]  + rhs.data[8],  lhs.data[12] + rhs.data[12],
			lhs.data[1] + rhs.data[1], lhs.data[5] + rhs.data[5], lhs.data[9]  + rhs.data[9],  lhs.data[13] + rhs.data[13],
			lhs.data[2] + rhs.data[2], lhs.data[6] + rhs.data[6], lhs.data[10] + rhs.data[10], lhs.data[14] + rhs.data[14],
			lhs.data[3] + rhs.data[3], lhs.data[7] + rhs.data[7], lhs.data[11] + rhs.data[11], lhs.data[15] + rhs.data[15]
		});
	}
	
	Projective3 operator- (const Projective3& lhs, const Projective3& rhs) {
		return Projective3({
			lhs.data[0] - rhs.data[0], lhs.data[4] - rhs.data[4], lhs.data[8]  - rhs.data[8],  lhs.data[12] - rhs.data[12],
			lhs.data[1] - rhs.data[1], lhs.data[5] - rhs.data[5], lhs.data[9]  - rhs.data[9],  lhs.data[13] - rhs.data[13],
			lhs.data[2] - rhs.data[2], lhs.data[6] - rhs.data[6], lhs.data[10] - rhs.data[10], lhs.data[14] - rhs.data[14],
			lhs.data[3] - rhs.data[3], lhs.data[7] - rhs.data[7], lhs.data[11] - rhs.data[11], lhs.data[15] - rhs.data[15]
		});
	}
	
	// Matrix multiplication
	Projective3 operator* (const Projective3& lhs, const Projective3& rhs) {
		Projective3 result(Projective3::ZEROS);
		for (int row = 0; row < 4; row++) {
			for (int col = 0; col < 4; col++) {
				for (int k = 0; k < 4; k++) {
					result[row, col] += lhs[row, k] * rhs[k, col];
				}
			}
		}
		
		return result;
	}
	
	Vector4 operator* (const Projective3& lhs, const Vector3& rhs) {
		return Vector4(
			lhs[0, 0] * rhs.x + lhs[0, 1] * rhs.y + lhs[0, 2] * rhs.z + lhs[0, 3],
			lhs[1, 0] * rhs.x + lhs[1, 1] * rhs.y + lhs[1, 2] * rhs.z + lhs[1, 3],
			lhs[2, 0] * rhs.x + lhs[2, 1] * rhs.y + lhs[2, 2] * rhs.z + lhs[2, 3],
			lhs[3, 0] * rhs.x + lhs[3, 1] * rhs.y + lhs[3, 2] * rhs.z + lhs[3, 3]
		);
	}
	
	Point4 operator* (const Projective3& lhs, const Point3& rhs)
	{ return (Point4) (lhs * (Vector3) rhs); }
	
	// Scalar arithmetic.
	Projective3 operator* (const Projective3& lhs, float rhs)
	{ return std::move(Projective3(lhs)) * rhs; }
	
	Projective3 operator* (float lhs, const Projective3& rhs)
	{ return lhs * std::move(Projective3(rhs)); }
	
	Projective3 operator/ (const Projective3& lhs, float rhs)
	{ return std::move(Projective3(lhs)) / rhs; }
	
	Projective3 operator/ (float lhs, const Projective3& rhs)
	{ return lhs / std::move(Projective3(rhs)); }
	
	void Projective3::operator*= (float rhs)
	{ *this = *this * rhs; }
	
	void Projective3::operator/= (float rhs)
	{ *this = *this / rhs; }
	
	// Scalar arithmetic r-value variants
	Projective3 operator* (Projective3&& lhs, float rhs) {
		for (int i = 0; i < 16; i++)
			lhs.data[i] = lhs.data[i] * rhs;
		
		return lhs;
	}
	
	Projective3 operator* (float lhs, Projective3&& rhs) {
		for (int i = 0; i < 16; i++)
			rhs.data[i] = lhs * rhs.data[i];
		
		return rhs;
	}
	
	Projective3 operator/ (Projective3&& lhs, float rhs) {
		for (int i = 0; i < 16; i++)
			lhs.data[i] = lhs.data[i] / rhs;
		
		return lhs;
	}
	
	Projective3 operator/ (float lhs, Projective3&& rhs) {
		for (int i = 0; i < 16; i++)
			rhs.data[i] = lhs / rhs.data[i];
		
		return rhs;
	}
	
	// String
	std::string Projective3::str() const {
		return std::format("\n[{:.2f}, {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}, {:.2f},\n {:.2f}, {:.2f}, {:.2f}, {:.2f}\n",
			data[0], data[4], data[8],  data[12],
			data[1], data[5], data[9],  data[13],
			data[2], data[6], data[10], data[14],
			data[3], data[7], data[11], data[15]
		);
	}
	
	std::ostream& operator<< (std::ostream& os, const Projective3& proj) {
		return os << proj.str();
	}
	
	// ---- Consts ---- //
	
	const Projective3 Projective3::IDENTITY({
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	});
	
	const Projective3 Projective3::ZEROS({
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0
	});
	
	const Projective3 Projective3::INVALID({
		NAN, NAN, NAN, NAN,
		NAN, NAN, NAN, NAN,
		NAN, NAN, NAN, NAN,
		NAN, NAN, NAN, NAN
	});
	
	void Projective3::assert_valid_identifiers(int row, int col) {
		assert(row == 0 || row == 1 || row == 2 || row == 3);
		assert(col == 0 || col == 1 || col == 2 || col == 3);
	}
}
