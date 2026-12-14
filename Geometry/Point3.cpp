
// TODO: Implement r-value variants.
namespace we::geo {
	Point3::Point3() : Point3(Point3::INVALID) {}
	Point3::Point3(float x, float y, float z) : x(x), y(y), z(z) {}

	Point3::Point3(const Vector3& vec) : x(vec.x), y(vec.y), z(vec.z) {}

	// ---- //
	Vector3 Point3::from(const Point3& source) const
	{ return *this - source; }

	Vector3 Point3::to(const Point3& destination) const
	{ return destination - *this; }

	void Point3::translate(Vector3 tra)
	{ *this += tra; }

	void Point3::scale(Vector3 sca)
	{ *this *= sca; }

	void Point3::rotate(Quaternion rot)
	{ *this = (*this).rotated(rot); }

	Point3 Point3::scaled(Vector3 tra)
	{ return *this * tra; }

	Point3 Point3::translated(Vector3 tra)
	{ return *this + tra; }

	Point3 Point3::rotated(Quaternion rot) {
		Quaternion p(0, x, y, z);
		Quaternion res = rot * p * ~rot;
		return Point3(res.x, res.y, res.z);
	}

	// Rotation
	void Point3::rotate(const Vector3& axis, float theta)
	{ this->rotate(Quaternion(axis, theta)); }

	Point3 Point3::rotated(const Vector3& axis, float theta) const&
	{ return std::move(Point3(*this)).rotated(axis, theta); }

	Point3 Point3::rotated(const Vector3& axis, float theta) &&
	{ this->rotate(axis, theta); return *this; }

	// ---- //
	float distance(const Point3& lhs, const Point3& rhs)
	{ return std::hypot(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }

	Point3 lerp(const Point3& lhs, const Point3& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }

	Point3 lerp(const Point3& a, const Point3& b, const Point3& c, float ta, float tb, float tc)
	{ return Point3(Vector3(a) * ta + Vector3(b) * tb + Vector3(c) * tc); }

	void Point3::floor()
	{ x = std::floor(x); y = std::floor(y); z = std::floor(z); }

	void Point3::ceil()
	{ x = std::ceil(x); y = std::ceil(y); z = std::ceil(z); }

	void Point3::round()
	{ x = std::round(x); y = std::round(y); z = std::round(z); }

	// ---- Operators accepting l-values ---- //
	// Comparison
	bool operator== (const Point3& lhs, const Point3& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }

	bool operator!= (const Point3& lhs, const Point3& rhs)
	{ return !(lhs == rhs); }

	bool approx_equal(const Point3& lhs, const Point3& rhs, float epsilon) {
		return (lhs - rhs).mag() < epsilon;
	}

	// Arithmetic
	Point3 operator- (const Point3& rhs)
	{ return Point3(-rhs.x, -rhs.y, -rhs.z); }

	Vector3 operator- (const Point3& lhs, const Point3& rhs)
	{ return Vector3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }

	// Translation
	Point3 operator+ (const Point3& lhs, const Vector3& rhs)
	{ return Point3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }

	Point3 operator+ (const Vector3& lhs, const Point3& rhs)
	{ return Point3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }

	Point3 operator- (const Point3& lhs, const Vector3& rhs)
	{ return Point3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }

	Point3 operator- (const Vector3& lhs, const Point3& rhs)
	{ return Point3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }

	// Scaling
	Point3 operator* (const Point3& lhs, const Vector3& rhs)
	{ return Point3(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }

	Point3 operator* (const Vector3& lhs, const Point3& rhs)
	{ return Point3(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }

	Point3 operator/ (const Point3& lhs, const Vector3& rhs)
	{ return Point3(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }

	Point3 operator/ (const Vector3& lhs, const Point3& rhs)
	{ return Point3(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }

	Point3 operator* (const Point3& lhs, float rhs)
	{ return Point3(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }

	Point3 operator* (float lhs, const Point3& rhs)
	{ return Point3(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }

	Point3 operator/ (const Point3& lhs, float rhs)
	{ return Point3(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }

	Point3 operator/ (float lhs, const Point3& rhs)
	{ return Point3(lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }

	// Combination arithmetic
	void Point3::operator+= (const Vector3& rhs)
	{ x += rhs.x; y += rhs.y; z += rhs.z; }

	void Point3::operator-= (const Vector3& rhs)
	{ x -= rhs.x; y -= rhs.y; z -= rhs.z; }

	void Point3::operator*= (const Vector3& rhs)
	{ x *= rhs.x; y *= rhs.y; z *= rhs.z; }

	void Point3::operator/= (const Vector3& rhs)
	{ x /= rhs.x; y /= rhs.y; z /= rhs.z; }

	// Swizzling
	Point2 Point3::xy() { return Point2(x, y); }
	Point2 Point3::xz() { return Point2(x, z); }
	Point2 Point3::yz() { return Point2(y, z); }

	Point2 Point3::yx() { return Point2(y, x); }
	Point2 Point3::zx() { return Point2(z, x); }
	Point2 Point3::zy() { return Point2(z, y); }

	// String
	std::string Point3::str() const {
		return std::format("({}, {}, {})", this->x, this->y, this->z);
	}

	std::ostream& operator<< (std::ostream& os, const Point3& vec) {
		return os << vec.str();
	}

	// ---- Consts ---- //
	const Point3 Point3::INVALID{NAN, NAN, NAN};
	const Point3 Point3::ZERO{0, 0, 0};
	const Point3 Point3::ONES{1, 1, 1};
}
