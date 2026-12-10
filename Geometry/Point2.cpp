
// TODO: Implement r-value variants.
namespace we::geo {
	Point2::Point2() : Point2(Point2::INVALID) {}
	Point2::Point2(float x, float y) : x(x), y(y) {}
	
	Point2::Point2(const Vector2& vec) : x(vec.x), y(vec.y) {}
	Point2::Point2(const Complex& comp) : x(comp.x), y(comp.y) {}
	
	Vector2 Point2::from(const Point2& source) const
	{ return *this - source; }
	
	Vector2 Point2::to(const Point2& destination) const
	{ return destination - *this; }
	
	void Point2::rotate(float theta)
	{ *this = (Complex&) *this * Complex(cos(theta), sin(theta)); }
	
	Point2 Point2::rotated(float theta) const&
	{ return std::move(Point2(*this)).rotated(theta); }
	
	Point2 Point2::rotated(float theta) &&
	{ this->rotate(theta); return *this; }
	
	float distance(const Point2& lhs, const Point2& rhs)
	{ return std::hypot(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	Point2 lerp(const Point2& lhs, const Point2& rhs, float t)
	{ return (rhs - lhs) * t + lhs; }
	
	Point2 lerp(const Point2& a, const Point2& b, const Point2& c, float ta, float tb, float tc)
	{ return Point2(Vector2(a) * ta + Vector2(b) * tb + Vector2(c) * tc); }
	
	void Point2::floor()
	{ x = std::floor(x); y = std::floor(y); }
	
	void Point2::ceil()
	{ x = std::ceil(x); y = std::ceil(y); }
	
	void Point2::round()
	{ x = std::round(x); y = std::round(y); }
	
	// Comparison
	bool operator== (const Point2& lhs, const Point2& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y; }
	
	bool operator!= (const Point2& lhs, const Point2& rhs)
	{ return !(lhs == rhs); }
	
	bool approx_equal(const Point2& lhs, const Point2& rhs, float epsilon) {
		return (lhs - rhs).mag() < epsilon;
	}
	
	// Operators accepting l-values.
	Vector2 operator- (const Point2& lhs, const Point2& rhs)
	{ return Vector2(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	// Translation
	Point2 operator+ (const Point2& lhs, const Vector2& rhs)
	{ return Point2(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Point2 operator+ (const Vector2& lhs, const Point2& rhs)
	{ return Point2(lhs.x + rhs.x, lhs.y + rhs.y); }
	
	Point2 operator- (const Point2& lhs, const Vector2& rhs)
	{ return Point2(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	Point2 operator- (const Vector2& lhs, const Point2& rhs)
	{ return Point2(lhs.x - rhs.x, lhs.y - rhs.y); }
	
	// Scaling
	Point2 operator* (const Point2& lhs, const Vector2& rhs)
	{ return Point2(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Point2 operator* (const Vector2& lhs, const Point2& rhs)
	{ return Point2(lhs.x * rhs.x, lhs.y * rhs.y); }
	
	Point2 operator/ (const Point2& lhs, const Vector2& rhs)
	{ return Point2(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	Point2 operator/ (const Vector2& lhs, const Point2& rhs)
	{ return Point2(lhs.x / rhs.x, lhs.y / rhs.y); }
	
	Point2 operator* (const Point2& lhs, float rhs)
	{ return Point2(lhs.x * rhs, lhs.y * rhs); }
	
	Point2 operator* (float lhs, const Point2& rhs)
	{ return Point2(lhs * rhs.x, lhs * rhs.y); }
	
	Point2 operator/ (const Point2& lhs, float rhs)
	{ return Point2(lhs.x / rhs, lhs.y / rhs); }
	
	Point2 operator/ (float lhs, const Point2& rhs)
	{ return Point2(lhs / rhs.x, lhs / rhs.y); }
	
	// Swizzling
	Point2 Point2::yx() { return Point2(y, x); }
	
	// String
	std::string Point2::str() const {
		return std::format("({}, {})", this->x, this->y);
	}
	
	std::ostream& operator<< (std::ostream& os, const Point2& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Point2 Point2::INVALID{NAN, NAN};
	const Point2 Point2::ZERO{0, 0};
	const Point2 Point2::ONES{1, 1};
}