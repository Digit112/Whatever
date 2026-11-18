
namespace we::geo {
	// Constructors
	Vector3f::Vector3f() : Vector3f(Vector3f::INVALID) {}
	Vector3f::Vector3f(float x, float y, float z) : x(x), y(y), z(z) {}
	
	Vector3f::Vector3f(const Point3f& vec) : x(vec.x), y(vec.y), z(vec.z) {}
	
	float Vector3f::sqr_mag() const
	{ return this->x*this->x + this->y*this->y + this->z*this->z; }
	
	float Vector3f::mag() const
	{ return std::hypot(this->x, this->y, this->z); }
	
	void Vector3f::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	// ---- Vector Ops (non-operator overloads) ---- //
	float dot(const Vector3f& lhs, const Vector3f& rhs)
	{ return lhs.x*rhs.x + lhs.y*rhs.y + lhs.z*rhs.z; }
	
	Vector3f cross(const Vector3f& lhs, const Vector3f& rhs)
	{ return Vector3f(lhs.y*rhs.z - lhs.z*rhs.y, lhs.z*rhs.x - lhs.x*rhs.z, lhs.x*rhs.y - lhs.y*rhs.x); }
	
	float angle_between(const Vector3f& lhs, const Vector3f& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector3f Vector3f::normalized() const&
	{ return std::move(Vector3f(*this)).normalized(); }
	
	Vector3f fabs(const Vector3f& vec)
	{ return fabs(std::move(Vector3f(vec))); }
	
	// ---- Vector Ops (non-operator overloads) accepting an r-value ref. ---- //
	Vector3f cross(const Vector3f& lhs, Vector3f&& rhs) {
		float rhs_x = rhs.x;
		float rhs_y = rhs.y;
		rhs.x = lhs.y*rhs.z - lhs.z*rhs.y;
		rhs.y = lhs.z*rhs_x - lhs.x*rhs.z;
		rhs.z = lhs.x*rhs_y - lhs.y*rhs_x;
		return rhs;
	}
	
	Vector3f Vector3f::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector3f fabs(Vector3f&& vec)
	{ vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); vec.z = std::abs(vec.z); return vec; }
	
	// Comparisons
	bool operator == (const Vector3f& lhs, const Vector3f& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator != (const Vector3f& lhs, const Vector3f& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector3f& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector3f& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector3f& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector3f& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector3f& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector3f& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector3f& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector3f& rhs) { return lhs >= rhs.mag(); }
	
	bool isnan(const Vector3f& vec)
	{ return std::isnan(vec.x) || std::isnan(vec.y) || std::isnan(vec.z); }
	
	// ---- Overloads accepting l-value refs ---- //
	Vector3f operator- (const Vector3f& vec)
	{ return Vector3f(-vec.x, -vec.y, -vec.z); }
	
	Vector3f operator+ (const Vector3f& lhs, const Vector3f& rhs)
	{ return Vector3f(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Vector3f operator- (const Vector3f& lhs, const Vector3f& rhs)
	{ return Vector3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Vector3f operator* (const Vector3f& lhs, const Vector3f& rhs)
	{ return Vector3f(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Vector3f operator/ (const Vector3f& lhs, const Vector3f& rhs)
	{ return Vector3f(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	void Vector3f::operator+= (const Vector3f& rhs)
	{ this->x += rhs.x; this->y += rhs.y; this->z += rhs.z; }
	
	void Vector3f::operator-= (const Vector3f& rhs)
	{ this->x -= rhs.x; this->y -= rhs.y; this->z -= rhs.z; }
	
	void Vector3f::operator*= (const Vector3f& rhs)
	{ this->x *= rhs.x; this->y *= rhs.y; this->z *= rhs.z; }
	
	void Vector3f::operator/= (const Vector3f& rhs)
	{ this->x /= rhs.x; this->y /= rhs.y; this->z /= rhs.z; }
	
	void Vector3f::operator*= (float rhs)
	{ this->x *= rhs; this->y *= rhs; this->z *= rhs; }
	
	void Vector3f::operator/= (float rhs)
	{ this->x /= rhs; this->y /= rhs; this->z /= rhs; }
	
	Vector3f operator* (const Vector3f& lhs, float rhs)
	{ return Vector3f(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Vector3f operator* (float lhs, const Vector3f& rhs)
	{ return Vector3f(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Vector3f operator/ (const Vector3f& lhs, float rhs)
	{ return Vector3f(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Vector3f operator/ (float lhs, const Vector3f& rhs)
	{ return Vector3f(lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// ---- Overloads accepting r-value ref ---- //
	// Arithmetic
	Vector3f operator- (Vector3f&& vec)
	{ vec.x = -vec.x; vec.y = -vec.y; vec.z = -vec.z; return vec; }
	
	Vector3f operator+ (const Vector3f& lhs, Vector3f&& rhs)
	{ rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; rhs.z = lhs.z + rhs.z; return rhs; }
	
	Vector3f operator- (const Vector3f& lhs, Vector3f&& rhs)
	{ rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; rhs.z = lhs.z - rhs.z; return rhs; }
	
	Vector3f operator* (const Vector3f& lhs, Vector3f&& rhs)
	{ rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; rhs.z = lhs.z * rhs.z; return rhs; }
	
	Vector3f operator/ (const Vector3f& lhs, Vector3f&& rhs)
	{ rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; rhs.z = lhs.z / rhs.z; return rhs; }
	
	Vector3f operator* (Vector3f&& lhs, float rhs)
	{ lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; lhs.z = lhs.z * rhs; return lhs; }
	
	Vector3f operator* (float lhs, Vector3f&& rhs)
	{ rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; rhs.z = lhs * rhs.z; return rhs; }
	
	Vector3f operator/ (Vector3f&& lhs, float rhs)
	{ lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; lhs.z = lhs.z / rhs; return lhs; }
	
	Vector3f operator/ (float lhs, Vector3f&& rhs)
	{ rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; rhs.z = lhs / rhs.z; return rhs; }
	
	// String
	std::string Vector3f::str() const {
		return std::format("({}, {}, {})", this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector3f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector3f Vector3f::RIGHT{1, 0, 0};
	const Vector3f Vector3f::LEFT{-1, 0, 0};
	const Vector3f Vector3f::FORWARD{0, 1, 0};
	const Vector3f Vector3f::BACKWARD{0, -1, 0};
	const Vector3f Vector3f::UP{0, 0, 1};
	const Vector3f Vector3f::DOWN{0, 0, -1};
	
	const Vector3f Vector3f::INVALID{NAN, NAN, NAN};
	const Vector3f Vector3f::ZERO{0, 0, 0};
}