
// TODO: Implement r-value variants.
namespace we::geo {
	Point4::Point4() : Point4(Point4::INVALID) {}
	Point4::Point4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	
	Point4::Point4(const Vector4& vec) : x(vec.x), y(vec.y), z(vec.z), w(vec.w) {}
	Point4::Point4(const Quaternion& quat) : x(quat.x), y(quat.y), z(quat.z), w(quat.w) {}
	
	Vector4 Point4::from(const Point4& source) const
	{ return *this - source; }
	
	Vector4 Point4::to(const Point4& destination) const
	{ return destination - *this; }
	
	float distance(const Point4& lhs, const Point4& rhs)
	{ return std::hypot(lhs.x - rhs.x, std::hypot(lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w)); }
	
	Point4 lerp(const Point4& lhs, const Point4& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }
	
	Point4 lerp(const Point4& a, const Point4& b, const Point4& c, float ta, float tb, float tc)
	{ return Point4(Vector4(a) * ta + Vector4(b) * tb + Vector4(c) * tc); }
	
	void Point4::floor()
	{ x = std::floor(x); y = std::floor(y); z = std::floor(z); w = std::floor(w); }
	
	void Point4::ceil()
	{ x = std::ceil(x); y = std::ceil(y); z = std::ceil(z); w = std::ceil(w); }
	
	void Point4::round()
	{ x = std::round(x); y = std::round(y); z = std::round(z); w = std::round(w); }
	
	// ---- Operators accepting l-values ---- //
	// Comparison
	bool operator== (const Point4& lhs, const Point4& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z && lhs.w == rhs.w; }
	
	bool operator!= (const Point4& lhs, const Point4& rhs)
	{ return !(lhs == rhs); }
	
	bool approx_equal(const Point4& lhs, const Point4& rhs, float epsilon) {
		return (lhs - rhs).mag() < epsilon;
	}
	
	// Arithmetic
	Vector4 operator- (const Point4& lhs, const Point4& rhs)
	{ return Vector4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w); }
	
	// Translation
	Point4 operator+ (const Point4& lhs, const Vector4& rhs)
	{ return Point4(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w); }
	
	Point4 operator+ (const Vector4& lhs, const Point4& rhs)
	{ return Point4(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w); }
	
	Point4 operator- (const Point4& lhs, const Vector4& rhs)
	{ return Point4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w); }
	
	Point4 operator- (const Vector4& lhs, const Point4& rhs)
	{ return Point4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w); }
	
	// Scaling
	Point4 operator* (const Point4& lhs, const Vector4& rhs)
	{ return Point4(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z, lhs.w * rhs.w); }
	
	Point4 operator* (const Vector4& lhs, const Point4& rhs)
	{ return Point4(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z, lhs.w * rhs.w); }
	
	Point4 operator/ (const Point4& lhs, const Vector4& rhs)
	{ return Point4(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z, lhs.w / rhs.w); }
	
	Point4 operator/ (const Vector4& lhs, const Point4& rhs)
	{ return Point4(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z, lhs.w / rhs.w); }
	
	Point4 operator* (const Point4& lhs, float rhs)
	{ return Point4(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs, lhs.w * rhs); }
	
	Point4 operator* (float lhs, const Point4& rhs)
	{ return Point4(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z, lhs * rhs.w); }
	
	Point4 operator/ (const Point4& lhs, float rhs)
	{ return Point4(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs, lhs.w / rhs); }
	
	Point4 operator/ (float lhs, const Point4& rhs)
	{ return Point4(lhs / rhs.x, lhs / rhs.y, lhs / rhs.z, lhs / rhs.w); }
	
	// Swizzling
	Point2 Point4::wx() const { return Point2(w, x); }
	Point2 Point4::wy() const { return Point2(w, y); }
	Point2 Point4::wz() const { return Point2(w, z); }
	Point2 Point4::xy() const { return Point2(x, y); }
	Point2 Point4::xz() const { return Point2(x, z); }
	Point2 Point4::yz() const { return Point2(y, z); }

	Point2 Point4::xw() const { return Point2(x, w); }
	Point2 Point4::yw() const { return Point2(y, w); }
	Point2 Point4::zw() const { return Point2(z, w); }
	Point2 Point4::yx() const { return Point2(y, x); }
	Point2 Point4::zx() const { return Point2(z, x); }
	Point2 Point4::zy() const { return Point2(z, y); }
	
	// String
	std::string Point4::str() const {
		return std::format("({}, {}, {}, {})", this->x, this->y, this->z, this->w);
	}
	
	std::ostream& operator<< (std::ostream& os, const Point4& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Point4 Point4::INVALID{NAN, NAN, NAN, NAN};
	const Point4 Point4::ZERO{0, 0, 0, 0};
	const Point4 Point4::ONES{1, 1, 1, 1};
}
