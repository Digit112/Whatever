
namespace we::geo {
	// Constructors
	Vector2::Vector2() : Vector2(Vector2::INVALID) {}
	Vector2::Vector2(float x, float y) : x(x), y(y) {}
	
	Vector2::Vector2(const Point2& vec) : x(vec.x), y(vec.y) {}
	Vector2::Vector2(const Complex& comp) : x(comp.x), y(comp.y) {}
	
	float Vector2::sqr_mag() const
	{ return this->x*this->x + this->y*this->y; }
	
	float Vector2::mag() const
	{ return std::hypot(this->x, this->y); }
	
	void Vector2::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	// ---- Vector Ops (non-operator overloads) ---- //
	float dot(const Vector2& lhs, const Vector2& rhs)
	{ return lhs.x*rhs.x + lhs.y*rhs.y; }
	
	float cross(const Vector2& lhs, const Vector2& rhs)
	{ return lhs.x * rhs.y - lhs.y * rhs.x; }
	
	float angle_between(const Vector2& lhs, const Vector2& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector2 Vector2::normalized() const&
	{ return std::move(Vector2(*this)).normalized(); }
	
	Vector2 fabs(const Vector2& vec)
	{ return fabs(std::move(Vector2(vec))); }
	
	// ---- Vector Ops (non-operator overloads) accepting an r-value ref. ---- //
	Vector2 Vector2::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector2 fabs(Vector2&& vec)
	{ vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); return vec; }
		
	Vector2 lerp(const Vector2& lhs, const Vector2& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }
	
	Vector2 lerp(const Vector2& a, const Vector2& b, const Vector2& c, float ta, float tb, float tc)
	{ return a * ta + b * tb + c * tc; }
	
	// Comparisons
	bool operator == (const Vector2& lhs, const Vector2& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y; }
	
	bool operator != (const Vector2& lhs, const Vector2& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector2& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector2& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector2& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector2& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector2& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector2& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector2& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector2& rhs) { return lhs >= rhs.mag(); }
	
	bool approx_equal(const Vector2& lhs, const Vector2& rhs, float epsilon)
	{ return lhs - rhs < epsilon; }
	
	bool isnan(const Vector2& vec)
	{ return std::isnan(vec.x) || std::isnan(vec.y); }
	
	// ---- Operator overloads accepting l-value refs ---- //
	Vector2 operator- (const Vector2& vec)
	{ return Vector2(-vec.x, -vec.y); }
	
	Vector2 operator+ (const Vector2& lhs, const Vector2& rhs)
	{ return Vector2(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Vector2 operator- (const Vector2& lhs, const Vector2& rhs)
	{ return Vector2(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	Vector2 operator* (const Vector2& lhs, const Vector2& rhs)
	{ return Vector2(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Vector2 operator/ (const Vector2& lhs, const Vector2& rhs)
	{ return Vector2(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	void Vector2::operator+= (const Vector2& rhs)
	{ this->x += rhs.x; this->y += rhs.y; }
	
	void Vector2::operator-= (const Vector2& rhs)
	{ this->x -= rhs.x; this->y -= rhs.y; }
	
	void Vector2::operator*= (const Vector2& rhs)
	{ this->x *= rhs.x; this->y *= rhs.y; }
	
	void Vector2::operator/= (const Vector2& rhs)
	{ this->x /= rhs.x; this->y /= rhs.y; }
	
	void Vector2::operator*= (float rhs)
	{ this->x *= rhs; this->y *= rhs; }
	
	void Vector2::operator/= (float rhs)
	{ this->x /= rhs; this->y /= rhs; }
	
	Vector2 operator* (const Vector2& lhs, float rhs)
	{ return Vector2(lhs.x * rhs, lhs.y * rhs); }
	
	Vector2 operator* (float lhs, const Vector2& rhs)
	{ return Vector2(lhs * rhs.x, lhs * rhs.y); }
	
	Vector2 operator/ (const Vector2& lhs, float rhs)
	{ return Vector2(lhs.x / rhs, lhs.y / rhs); }
	
	Vector2 operator/ (float lhs, const Vector2& rhs)
	{ return Vector2(lhs / rhs.x, lhs / rhs.y); }
	
	// ---- Operator overloads accepting r-value refs ---- //
	// Arithmetic
	Vector2 operator- (Vector2&& vec)
	{ vec.x = -vec.x; vec.y = -vec.y; return vec; }
	
	Vector2 operator+ (const Vector2& lhs, Vector2&& rhs)
	{ rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; return rhs; }
	
	Vector2 operator- (const Vector2& lhs, Vector2&& rhs)
	{ rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; return rhs; }
	
	Vector2 operator* (const Vector2& lhs, Vector2&& rhs)
	{ rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; return rhs; }
	
	Vector2 operator/ (const Vector2& lhs, Vector2&& rhs)
	{ rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; return rhs; }
	
	Vector2 operator* (Vector2&& lhs, float rhs)
	{ lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; return lhs; }
	
	Vector2 operator* (float lhs, Vector2&& rhs)
	{ rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; return rhs; }
	
	Vector2 operator/ (Vector2&& lhs, float rhs)
	{ lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; return lhs; }
	
	Vector2 operator/ (float lhs, Vector2&& rhs)
	{ rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; return rhs; }
	
	// String
	std::string Vector2::str() const {
		return std::format("({}, {})", this->x, this->y);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector2& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector2 Vector2::INVALID{NAN, NAN};
	const Vector2 Vector2::ZERO{0, 0};
	const Vector2 Vector2::ONES{1, 1};
}