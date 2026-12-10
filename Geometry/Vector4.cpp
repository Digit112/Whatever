#include <cmath>
namespace we::geo {
	// Constructors
	Vector4::Vector4() : Vector4(Vector4::INVALID) {}
	Vector4::Vector4(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
	
	Vector4::Vector4(const Point4& vec) : w(vec.w), x(vec.x), y(vec.y), z(vec.z) {}
	Vector4::Vector4(const Quaternion& quat) : w(quat.w), x(quat.x), y(quat.y), z(quat.z) {}
	
	float Vector4::sqr_mag() const
	{ return this->w*this->w + this->x*this->x + this->y*this->y + this->z*this->z; }
	
	float Vector4::mag() const
	{ return std::hypot(std::hypot(this->w, this->x, this->y), this->z); }
	
	void Vector4::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	// ---- Vector Ops (non-operator overloads) ---- //
	float dot(const Vector4& lhs, const Vector4& rhs)
	{ return lhs.w*rhs.w + lhs.x*rhs.x + lhs.y*rhs.y + lhs.z*rhs.z; }
	
	float angle_between(const Vector4& lhs, const Vector4& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector4 Vector4::normalized() const&
	{ return std::move(Vector4(*this)).normalized(); }
	
	Vector4 fabs(const Vector4& vec)
	{ return fabs(std::move(Vector4(vec))); }
	
	Vector4 Vector4::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector4 fabs(Vector4&& vec)
	{ vec.w = std::abs(vec.w); vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); vec.z = std::abs(vec.z); return vec; }
		
	Vector4 lerp(const Vector4& lhs, const Vector4& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }
	
	Vector4 lerp(const Vector4& a, const Vector4& b, const Vector4& c, float ta, float tb, float tc)
	{ return a * ta + b * tb + c * tc; }
	
	// Comparisons
	bool operator == (const Vector4& lhs, const Vector4& rhs)
	{ return lhs.w == rhs.w && lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator != (const Vector4& lhs, const Vector4& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector4& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector4& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector4& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector4& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector4& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector4& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector4& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector4& rhs) { return lhs >= rhs.mag(); }
	
	bool approx_equal(const Vector4& lhs, const Vector4& rhs, float epsilon)
	{ return lhs - rhs < epsilon; }
	
	bool isnan(const Vector4& vec)
	{ return std::isnan(vec.w) || std::isnan(vec.x) || std::isnan(vec.y) || std::isnan(vec.z); }
	
	// ---- Overloads accepting l-value refs ---- //
	Vector4 operator- (const Vector4& vec)
	{ return Vector4(-vec.w, -vec.x, -vec.y, -vec.z); }
	
	Vector4 operator+ (const Vector4& lhs, const Vector4& rhs)
	{ return Vector4(lhs.w  + rhs.w, lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Vector4 operator- (const Vector4& lhs, const Vector4& rhs)
	{ return Vector4(lhs.w - rhs.w, lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Vector4 operator* (const Vector4& lhs, const Vector4& rhs)
	{ return Vector4(lhs.w * rhs.w, lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Vector4 operator/ (const Vector4& lhs, const Vector4& rhs)
	{ return Vector4(lhs.w / rhs.w, lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	void Vector4::operator+= (const Vector4& rhs)
	{ this->w += rhs.w; this->x += rhs.x; this->y += rhs.y; this->z += rhs.z; }
	
	void Vector4::operator-= (const Vector4& rhs)
	{ this->w -= rhs.w; this->x -= rhs.x; this->y -= rhs.y; this->z -= rhs.z; }
	
	void Vector4::operator*= (const Vector4& rhs)
	{ this->w *= rhs.w; this->x *= rhs.x; this->y *= rhs.y; this->z *= rhs.z; }
	
	void Vector4::operator/= (const Vector4& rhs)
	{ this->w /= rhs.w; this->x /= rhs.x; this->y /= rhs.y; this->z /= rhs.z; }
	
	void Vector4::operator*= (float rhs)
	{ this->w *= rhs; this->x *= rhs; this->y *= rhs; this->z *= rhs; }
	
	void Vector4::operator/= (float rhs)
	{ this->w /= rhs; this->x /= rhs; this->y /= rhs; this->z /= rhs; }
	
	Vector4 operator* (const Vector4& lhs, float rhs)
	{ return Vector4(lhs.w * rhs, lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Vector4 operator* (float lhs, const Vector4& rhs)
	{ return Vector4(lhs * rhs.w, lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Vector4 operator/ (const Vector4& lhs, float rhs)
	{ return Vector4(lhs.w / rhs, lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Vector4 operator/ (float lhs, const Vector4& rhs)
	{ return Vector4(lhs / rhs.w, lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// ---- Overloads accepting r-value ref ---- //
	// Arithmetic
	Vector4 operator- (Vector4&& vec)
	{ vec.w = -vec.w; vec.x = -vec.x; vec.y = -vec.y; vec.z = -vec.z; return vec; }
	
	Vector4 operator+ (const Vector4& lhs, Vector4&& rhs)
	{ rhs.w = lhs.w + rhs.w; rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; rhs.z = lhs.z + rhs.z; return rhs; }
	
	Vector4 operator- (const Vector4& lhs, Vector4&& rhs)
	{ rhs.w = lhs.w - rhs.w; rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; rhs.z = lhs.z - rhs.z; return rhs; }
	
	Vector4 operator* (const Vector4& lhs, Vector4&& rhs)
	{ rhs.w = lhs.w * rhs.w; rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; rhs.z = lhs.z * rhs.z; return rhs; }
	
	Vector4 operator/ (const Vector4& lhs, Vector4&& rhs)
	{ rhs.w = lhs.w / rhs.w; rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; rhs.z = lhs.z / rhs.z; return rhs; }
	
	Vector4 operator* (Vector4&& lhs, float rhs)
	{ lhs.w = lhs.w * rhs; lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; lhs.z = lhs.z * rhs; return lhs; }
	
	Vector4 operator* (float lhs, Vector4&& rhs)
	{ rhs.w = lhs * rhs.w; rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; rhs.z = lhs * rhs.z; return rhs; }
	
	Vector4 operator/ (Vector4&& lhs, float rhs)
	{ lhs.w = lhs.w / rhs; lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; lhs.z = lhs.z / rhs; return lhs; }
	
	Vector4 operator/ (float lhs, Vector4&& rhs)
	{ rhs.w = lhs / rhs.w; rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; rhs.z = lhs / rhs.z; return rhs; }
	
	// String
	std::string Vector4::str() const {
		return std::format("({}, {}, {}, {})", this->w, this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector4& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector4 Vector4::INVALID{NAN, NAN, NAN, NAN};
	const Vector4 Vector4::ZERO{0, 0, 0, 0};
	const Vector4 Vector4::ONES{1, 1, 1, 1};
}