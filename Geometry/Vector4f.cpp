#include <cmath>
namespace we::geo {
	// Constructors
	Vector4f::Vector4f() : Vector4f(Vector4f::INVALID) {}
	Vector4f::Vector4f(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
	
	Vector4f::Vector4f(const Point4f& vec) : w(vec.w), x(vec.x), y(vec.y), z(vec.z) {}
	Vector4f::Vector4f(const Quaternion& quat) : w(quat.w), x(quat.x), y(quat.y), z(quat.z) {}
	
	float Vector4f::sqr_mag() const
	{ return this->w*this->w + this->x*this->x + this->y*this->y + this->z*this->z; }
	
	float Vector4f::mag() const
	{ return std::hypot(std::hypot(this->w, this->x, this->y), this->z); }
	
	void Vector4f::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	// ---- Vector Ops (non-operator overloads) ---- //
	float dot(const Vector4f& lhs, const Vector4f& rhs)
	{ return lhs.w*rhs.w + lhs.x*rhs.x + lhs.y*rhs.y + lhs.z*rhs.z; }
	
	float angle_between(const Vector4f& lhs, const Vector4f& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector4f Vector4f::normalized() const&
	{ return std::move(Vector4f(*this)).normalized(); }
	
	Vector4f fabs(const Vector4f& vec)
	{ return fabs(std::move(Vector4f(vec))); }
	
	Vector4f Vector4f::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector4f fabs(Vector4f&& vec)
	{ vec.w = std::abs(vec.w); vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); vec.z = std::abs(vec.z); return vec; }
	
	// Comparisons
	bool operator == (const Vector4f& lhs, const Vector4f& rhs)
	{ return lhs.w == rhs.w && lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator != (const Vector4f& lhs, const Vector4f& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector4f& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector4f& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector4f& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector4f& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector4f& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector4f& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector4f& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector4f& rhs) { return lhs >= rhs.mag(); }
	
	bool isnan(const Vector4f& vec)
	{ return std::isnan(vec.w) || std::isnan(vec.x) || std::isnan(vec.y) || std::isnan(vec.z); }
	
	// ---- Overloads accepting l-value refs ---- //
	Vector4f operator- (const Vector4f& vec)
	{ return Vector4f(-vec.w, -vec.x, -vec.y, -vec.z); }
	
	Vector4f operator+ (const Vector4f& lhs, const Vector4f& rhs)
	{ return Vector4f(lhs.w  + rhs.w, lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Vector4f operator- (const Vector4f& lhs, const Vector4f& rhs)
	{ return Vector4f(lhs.w - rhs.w, lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Vector4f operator* (const Vector4f& lhs, const Vector4f& rhs)
	{ return Vector4f(lhs.w * rhs.w, lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Vector4f operator/ (const Vector4f& lhs, const Vector4f& rhs)
	{ return Vector4f(lhs.w / rhs.w, lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	void Vector4f::operator+= (const Vector4f& rhs)
	{ this->w += rhs.w; this->x += rhs.x; this->y += rhs.y; this->z += rhs.z; }
	
	void Vector4f::operator-= (const Vector4f& rhs)
	{ this->w -= rhs.w; this->x -= rhs.x; this->y -= rhs.y; this->z -= rhs.z; }
	
	void Vector4f::operator*= (const Vector4f& rhs)
	{ this->w *= rhs.w; this->x *= rhs.x; this->y *= rhs.y; this->z *= rhs.z; }
	
	void Vector4f::operator/= (const Vector4f& rhs)
	{ this->w /= rhs.w; this->x /= rhs.x; this->y /= rhs.y; this->z /= rhs.z; }
	
	void Vector4f::operator*= (float rhs)
	{ this->w *= rhs; this->x *= rhs; this->y *= rhs; this->z *= rhs; }
	
	void Vector4f::operator/= (float rhs)
	{ this->w /= rhs; this->x /= rhs; this->y /= rhs; this->z /= rhs; }
	
	Vector4f operator* (const Vector4f& lhs, float rhs)
	{ return Vector4f(lhs.w * rhs, lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Vector4f operator* (float lhs, const Vector4f& rhs)
	{ return Vector4f(lhs * rhs.w, lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Vector4f operator/ (const Vector4f& lhs, float rhs)
	{ return Vector4f(lhs.w / rhs, lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Vector4f operator/ (float lhs, const Vector4f& rhs)
	{ return Vector4f(lhs / rhs.w, lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// ---- Overloads accepting r-value ref ---- //
	// Arithmetic
	Vector4f operator- (Vector4f&& vec)
	{ vec.w = -vec.w; vec.x = -vec.x; vec.y = -vec.y; vec.z = -vec.z; return vec; }
	
	Vector4f operator+ (const Vector4f& lhs, Vector4f&& rhs)
	{ rhs.w = lhs.w + rhs.w; rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; rhs.z = lhs.z + rhs.z; return rhs; }
	
	Vector4f operator- (const Vector4f& lhs, Vector4f&& rhs)
	{ rhs.w = lhs.w - rhs.w; rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; rhs.z = lhs.z - rhs.z; return rhs; }
	
	Vector4f operator* (const Vector4f& lhs, Vector4f&& rhs)
	{ rhs.w = lhs.w * rhs.w; rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; rhs.z = lhs.z * rhs.z; return rhs; }
	
	Vector4f operator/ (const Vector4f& lhs, Vector4f&& rhs)
	{ rhs.w = lhs.w / rhs.w; rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; rhs.z = lhs.z / rhs.z; return rhs; }
	
	Vector4f operator* (Vector4f&& lhs, float rhs)
	{ lhs.w = lhs.w * rhs; lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; lhs.z = lhs.z * rhs; return lhs; }
	
	Vector4f operator* (float lhs, Vector4f&& rhs)
	{ rhs.w = lhs * rhs.w; rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; rhs.z = lhs * rhs.z; return rhs; }
	
	Vector4f operator/ (Vector4f&& lhs, float rhs)
	{ lhs.w = lhs.w / rhs; lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; lhs.z = lhs.z / rhs; return lhs; }
	
	Vector4f operator/ (float lhs, Vector4f&& rhs)
	{ rhs.w = lhs / rhs.w; rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; rhs.z = lhs / rhs.z; return rhs; }
	
	// String
	std::string Vector4f::str() const {
		return std::format("({}, {}, {}, {})", this->w, this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector4f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector4f Vector4f::INVALID{NAN, NAN, NAN, NAN};
	const Vector4f Vector4f::ZERO{0, 0, 0, 0};
}