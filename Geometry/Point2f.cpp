
// TODO: Implement r-value variants.
namespace we::geo {
	Point2f::Point2f() : Point2f(Point2f::INVALID) {}
	Point2f::Point2f(float x, float y) : x(x), y(y) {}
	
	Point2f::Point2f(const Vector2f& vec) : x(vec.x), y(vec.y) {}
	Point2f::Point2f(const Complex& comp) : x(comp.x), y(comp.y) {}
	
	Vector2f Point2f::from(const Point2f& source) const
	{ return *this - source; }
	
	Vector2f Point2f::to(const Point2f& destination) const
	{ return destination - *this; }
	
	void Point2f::rotate(float theta)
	{ *this = (Complex&) *this * Complex(cos(theta), sin(theta)); }
	
	Point2f Point2f::rotated(float theta) const&
	{ return std::move(Point2f(*this)).rotated(theta); }
	
	Point2f Point2f::rotated(float theta) &&
	{ this->rotate(theta); return *this; }
	
	float distance(const Point2f& lhs, const Point2f& rhs)
	{ return std::hypot(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	// Comparison
	bool operator== (const Point2f& lhs, const Point2f& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y; }
	
	bool operator!= (const Point2f& lhs, const Point2f& rhs)
	{ return !(lhs == rhs); }
	
	// Lexicographic comparison ensures strict ordering
	bool operator< (const Point2f& lhs, const Point2f& rhs)
	{ return lhs.x < rhs.x || (lhs.x == rhs.x && lhs.y < rhs.y); }
	
	bool operator> (const Point2f& lhs, const Point2f& rhs)
	{ return lhs.x > rhs.x || (lhs.x == rhs.x && lhs.y > rhs.y); }
	
	bool operator<= (const Point2f& lhs, const Point2f& rhs)
	{ return lhs < rhs || lhs == rhs; }
	
	bool operator>= (const Point2f& lhs, const Point2f& rhs)
	{ return lhs > rhs || lhs == rhs; }
	
	// Operators accepting l-values.
	Vector2f operator- (const Point2f& lhs, const Point2f& rhs)
	{ return Vector2f(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	// Translation
	Point2f operator+ (const Point2f& lhs, const Vector2f& rhs)
	{ return Point2f(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Point2f operator+ (const Vector2f& lhs, const Point2f& rhs)
	{ return Point2f(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Point2f operator- (const Point2f& lhs, const Vector2f& rhs)
	{ return Point2f(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	Point2f operator- (const Vector2f& lhs, const Point2f& rhs)
	{ return Point2f(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	// Scaling
	Point2f operator* (const Point2f& lhs, const Vector2f& rhs)
	{ return Point2f(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Point2f operator* (const Vector2f& lhs, const Point2f& rhs)
	{ return Point2f(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Point2f operator/ (const Point2f& lhs, const Vector2f& rhs)
	{ return Point2f(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	Point2f operator/ (const Vector2f& lhs, const Point2f& rhs)
	{ return Point2f(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	Point2f operator* (const Point2f& lhs, float rhs)
	{ return Point2f(lhs.x * rhs, lhs.y * rhs); }
	
	Point2f operator* (float lhs, const Point2f& rhs)
	{ return Point2f(lhs * rhs.x, lhs * rhs.y); }
	
	Point2f operator/ (const Point2f& lhs, float rhs)
	{ return Point2f(lhs.x / rhs, lhs.y / rhs); }
	
	Point2f operator/ (float lhs, const Point2f& rhs)
	{ return Point2f(lhs / rhs.x, lhs / rhs.y); }
	
	// String
	std::string Point2f::str() const {
		return std::format("({}, {})", this->x, this->y);
	}
	
	std::ostream& operator<< (std::ostream& os, const Point2f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Point2f Point2f::INVALID{NAN, NAN};
	const Point2f Point2f::ZERO{0, 0};
}