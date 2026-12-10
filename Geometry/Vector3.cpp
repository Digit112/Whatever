
namespace we::geo {
	// Constructors
	Vector3::Vector3() : Vector3(Vector3::INVALID) {}
	Vector3::Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
	
	Vector3::Vector3(const Point3& vec) : x(vec.x), y(vec.y), z(vec.z) {}
	
	// ---- Vector Ops (non-operator overloads) ---- //
	void Vector3::translate(Vector3 tra)
	{ *this += tra; }
	
	void Vector3::scale(Vector3 sca)
	{ *this *= sca; }
	
	void Vector3::rotate(Quaternion rot)
	{ *this = (*this).rotated(rot); }
	
	Vector3 Vector3::scaled(Vector3 tra)
	{ return *this * tra; }
	
	Vector3 Vector3::translated(Vector3 tra)
	{ return *this + tra; }
	
	Vector3 Vector3::rotated(Quaternion rot) {
		Quaternion p(0, x, y, z);
		Quaternion res = rot * p * ~rot;
		return Vector3(res.x, res.y, res.z);
	}
	
	float Vector3::sqr_mag() const
	{ return this->x*this->x + this->y*this->y + this->z*this->z; }
	
	float Vector3::mag() const
	{ return std::hypot(this->x, this->y, this->z); }
	
	void Vector3::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	float dot(const Vector3& lhs, const Vector3& rhs)
	{ return lhs.x*rhs.x + lhs.y*rhs.y + lhs.z*rhs.z; }
	
	Vector3 cross(const Vector3& lhs, const Vector3& rhs)
	{ return Vector3(lhs.y*rhs.z - lhs.z*rhs.y, lhs.z*rhs.x - lhs.x*rhs.z, lhs.x*rhs.y - lhs.y*rhs.x); }
	
	float angle_between(const Vector3& lhs, const Vector3& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector3 Vector3::normalized() const&
	{ return std::move(Vector3(*this)).normalized(); }
	
	Vector3 fabs(const Vector3& vec)
	{ return fabs(std::move(Vector3(vec))); }
		
	Vector3 lerp(const Vector3& lhs, const Vector3& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }
	
	Vector3 lerp(const Vector3& a, const Vector3& b, const Vector3& c, float ta, float tb, float tc)
	{ return a * ta + b * tb + c * tc; }
	
	// ---- Vector Ops (non-operator overloads) accepting an r-value ref. ---- //
	Vector3 cross(const Vector3& lhs, Vector3&& rhs) {
		float rhs_x = rhs.x;
		float rhs_y = rhs.y;
		rhs.x = lhs.y*rhs.z - lhs.z*rhs.y;
		rhs.y = lhs.z*rhs_x - lhs.x*rhs.z;
		rhs.z = lhs.x*rhs_y - lhs.y*rhs_x;
		return rhs;
	}
	
	Vector3 Vector3::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector3 fabs(Vector3&& vec)
	{ vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); vec.z = std::abs(vec.z); return vec; }
	
	// Comparisons
	bool operator == (const Vector3& lhs, const Vector3& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator != (const Vector3& lhs, const Vector3& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector3& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector3& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector3& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector3& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector3& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector3& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector3& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector3& rhs) { return lhs >= rhs.mag(); }
	
	bool approx_equal(const Vector3& lhs, const Vector3& rhs, float epsilon)
	{ return lhs - rhs < epsilon; }
	
	bool isnan(const Vector3& vec)
	{ return std::isnan(vec.x) || std::isnan(vec.y) || std::isnan(vec.z); }
	
	// ---- Overloads accepting l-value refs ---- //
	Vector3 operator- (const Vector3& vec)
	{ return Vector3(-vec.x, -vec.y, -vec.z); }
	
	Vector3 operator+ (const Vector3& lhs, const Vector3& rhs)
	{ return Vector3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Vector3 operator- (const Vector3& lhs, const Vector3& rhs)
	{ return Vector3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Vector3 operator* (const Vector3& lhs, const Vector3& rhs)
	{ return Vector3(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Vector3 operator/ (const Vector3& lhs, const Vector3& rhs)
	{ return Vector3(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	void Vector3::operator+= (const Vector3& rhs)
	{ this->x += rhs.x; this->y += rhs.y; this->z += rhs.z; }
	
	void Vector3::operator-= (const Vector3& rhs)
	{ this->x -= rhs.x; this->y -= rhs.y; this->z -= rhs.z; }
	
	void Vector3::operator*= (const Vector3& rhs)
	{ this->x *= rhs.x; this->y *= rhs.y; this->z *= rhs.z; }
	
	void Vector3::operator/= (const Vector3& rhs)
	{ this->x /= rhs.x; this->y /= rhs.y; this->z /= rhs.z; }
	
	void Vector3::operator*= (float rhs)
	{ this->x *= rhs; this->y *= rhs; this->z *= rhs; }
	
	void Vector3::operator/= (float rhs)
	{ this->x /= rhs; this->y /= rhs; this->z /= rhs; }
	
	Vector3 operator* (const Vector3& lhs, float rhs)
	{ return Vector3(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Vector3 operator* (float lhs, const Vector3& rhs)
	{ return Vector3(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Vector3 operator/ (const Vector3& lhs, float rhs)
	{ return Vector3(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Vector3 operator/ (float lhs, const Vector3& rhs)
	{ return Vector3(lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// ---- Overloads accepting r-value ref ---- //
	// Arithmetic
	Vector3 operator- (Vector3&& vec)
	{ vec.x = -vec.x; vec.y = -vec.y; vec.z = -vec.z; return vec; }
	
	Vector3 operator+ (const Vector3& lhs, Vector3&& rhs)
	{ rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; rhs.z = lhs.z + rhs.z; return rhs; }
	
	Vector3 operator- (const Vector3& lhs, Vector3&& rhs)
	{ rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; rhs.z = lhs.z - rhs.z; return rhs; }
	
	Vector3 operator* (const Vector3& lhs, Vector3&& rhs)
	{ rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; rhs.z = lhs.z * rhs.z; return rhs; }
	
	Vector3 operator/ (const Vector3& lhs, Vector3&& rhs)
	{ rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; rhs.z = lhs.z / rhs.z; return rhs; }
	
	Vector3 operator* (Vector3&& lhs, float rhs)
	{ lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; lhs.z = lhs.z * rhs; return lhs; }
	
	Vector3 operator* (float lhs, Vector3&& rhs)
	{ rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; rhs.z = lhs * rhs.z; return rhs; }
	
	Vector3 operator/ (Vector3&& lhs, float rhs)
	{ lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; lhs.z = lhs.z / rhs; return lhs; }
	
	Vector3 operator/ (float lhs, Vector3&& rhs)
	{ rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; rhs.z = lhs / rhs.z; return rhs; }
	
	// String
	std::string Vector3::str() const {
		return std::format("({}, {}, {})", this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector3& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector3 Vector3::RIGHT{1, 0, 0};
	const Vector3 Vector3::LEFT{-1, 0, 0};
	const Vector3 Vector3::FORWARD{0, 1, 0};
	const Vector3 Vector3::BACKWARD{0, -1, 0};
	const Vector3 Vector3::UP{0, 0, 1};
	const Vector3 Vector3::DOWN{0, 0, -1};
	
	const Vector3 Vector3::INVALID{NAN, NAN, NAN};
	const Vector3 Vector3::ZERO{0, 0, 0};
	const Vector3 Vector3::ONES{1, 1, 1};
}