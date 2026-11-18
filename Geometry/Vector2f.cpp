
namespace we::geo {
	// Constructors
	Vector2f::Vector2f() : Vector2f(Vector2f::INVALID) {}
	Vector2f::Vector2f(float x, float y) : x(x), y(y) {}
	
	Vector2f::Vector2f(const Point2f& vec) : x(vec.x), y(vec.y) {}
	Vector2f::Vector2f(const Complex& comp) : x(comp.x), y(comp.y) {}
	
	float Vector2f::sqr_mag() const
	{ return this->x*this->x + this->y*this->y; }
	
	float Vector2f::mag() const
	{ return std::hypot(this->x, this->y); }
	
	void Vector2f::normalize()
	{ if (sqr_mag() > 0) *this /= this->mag(); }
	
	// ---- Vector Ops (non-operator overloads) ---- //
	float dot(const Vector2f& lhs, const Vector2f& rhs)
	{ return lhs.x*rhs.x + lhs.y*rhs.y; }
	
	float angle_between(const Vector2f& lhs, const Vector2f& rhs)
	{ return acos(dot(lhs, rhs) / lhs.mag() / rhs.mag()); }
	
	Vector2f Vector2f::normalized() const&
	{ return std::move(Vector2f(*this)).normalized(); }
	
	Vector2f fabs(const Vector2f& vec)
	{ return fabs(std::move(Vector2f(vec))); }
	
	// ---- Vector Ops (non-operator overloads) accepting an r-value ref. ---- //
	Vector2f Vector2f::normalized() &&
	{ this->normalize(); return *this; }
	
	Vector2f fabs(Vector2f&& vec)
	{ vec.x = std::abs(vec.x); vec.y = std::abs(vec.y); return vec; }
	
	// Comparisons
	bool operator == (const Vector2f& lhs, const Vector2f& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y; }
	
	bool operator != (const Vector2f& lhs, const Vector2f& rhs)
	{ return !(lhs == rhs); }
	
	// Compares a float to magnitude
	bool operator< (const Vector2f& lhs, float rhs)  { return lhs.mag() < rhs; }
	bool operator> (const Vector2f& lhs, float rhs)  { return lhs.mag() > rhs; }
	bool operator< (float lhs, const Vector2f& rhs)  { return lhs < rhs.mag(); }
	bool operator> (float lhs, const Vector2f& rhs)  { return lhs > rhs.mag(); }

	bool operator<= (const Vector2f& lhs, float rhs) { return lhs.mag() <= rhs; }
	bool operator>= (const Vector2f& lhs, float rhs) { return lhs.mag() >= rhs; }
	bool operator<= (float lhs, const Vector2f& rhs) { return lhs <= rhs.mag(); }
	bool operator>= (float lhs, const Vector2f& rhs) { return lhs >= rhs.mag(); }
	
	bool isnan(const Vector2f& vec)
	{ return std::isnan(vec.x) || std::isnan(vec.y); }
	
	// ---- Operator overloads accepting l-value refs ---- //
	Vector2f operator- (const Vector2f& vec)
	{ return Vector2f(-vec.x, -vec.y); }
	
	Vector2f operator+ (const Vector2f& lhs, const Vector2f& rhs)
	{ return Vector2f(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Vector2f operator- (const Vector2f& lhs, const Vector2f& rhs)
	{ return Vector2f(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	Vector2f operator* (const Vector2f& lhs, const Vector2f& rhs)
	{ return Vector2f(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Vector2f operator/ (const Vector2f& lhs, const Vector2f& rhs)
	{ return Vector2f(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	void Vector2f::operator+= (const Vector2f& rhs)
	{ this->x += rhs.x; this->y += rhs.y; }
	
	void Vector2f::operator-= (const Vector2f& rhs)
	{ this->x -= rhs.x; this->y -= rhs.y; }
	
	void Vector2f::operator*= (const Vector2f& rhs)
	{ this->x *= rhs.x; this->y *= rhs.y; }
	
	void Vector2f::operator/= (const Vector2f& rhs)
	{ this->x /= rhs.x; this->y /= rhs.y; }
	
	void Vector2f::operator*= (float rhs)
	{ this->x *= rhs; this->y *= rhs; }
	
	void Vector2f::operator/= (float rhs)
	{ this->x /= rhs; this->y /= rhs; }
	
	Vector2f operator* (const Vector2f& lhs, float rhs)
	{ return Vector2f(lhs.x * rhs, lhs.y * rhs); }
	
	Vector2f operator* (float lhs, const Vector2f& rhs)
	{ return Vector2f(lhs * rhs.x, lhs * rhs.y); }
	
	Vector2f operator/ (const Vector2f& lhs, float rhs)
	{ return Vector2f(lhs.x / rhs, lhs.y / rhs); }
	
	Vector2f operator/ (float lhs, const Vector2f& rhs)
	{ return Vector2f(lhs / rhs.x, lhs / rhs.y); }
	
	// ---- Operator overloads accepting r-value refs ---- //
	// Arithmetic
	Vector2f operator- (Vector2f&& vec)
	{ vec.x = -vec.x; vec.y = -vec.y; return vec; }
	
	Vector2f operator+ (const Vector2f& lhs, Vector2f&& rhs)
	{ rhs.x = lhs.x + rhs.x; rhs.y = lhs.y + rhs.y; return rhs; }
	
	Vector2f operator- (const Vector2f& lhs, Vector2f&& rhs)
	{ rhs.x = lhs.x - rhs.x; rhs.y = lhs.y - rhs.y; return rhs; }
	
	Vector2f operator* (const Vector2f& lhs, Vector2f&& rhs)
	{ rhs.x = lhs.x * rhs.x; rhs.y = lhs.y * rhs.y; return rhs; }
	
	Vector2f operator/ (const Vector2f& lhs, Vector2f&& rhs)
	{ rhs.x = lhs.x / rhs.x; rhs.y = lhs.y / rhs.y; return rhs; }
	
	Vector2f operator* (Vector2f&& lhs, float rhs)
	{ lhs.x = lhs.x * rhs; lhs.y = lhs.y * rhs; return lhs; }
	
	Vector2f operator* (float lhs, Vector2f&& rhs)
	{ rhs.x = lhs * rhs.x; rhs.y = lhs * rhs.y; return rhs; }
	
	Vector2f operator/ (Vector2f&& lhs, float rhs)
	{ lhs.x = lhs.x / rhs; lhs.y = lhs.y / rhs; return lhs; }
	
	Vector2f operator/ (float lhs, Vector2f&& rhs)
	{ rhs.x = lhs / rhs.x; rhs.y = lhs / rhs.y; return rhs; }
	
	// String
	std::string Vector2f::str() const {
		return std::format("({}, {})", this->x, this->y);
	}
	
	std::ostream& operator<< (std::ostream& os, const Vector2f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Vector2f Vector2f::INVALID{NAN, NAN};
	const Vector2f Vector2f::ZERO{0, 0};
}