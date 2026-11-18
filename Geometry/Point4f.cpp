
// TODO: Implement r-value variants.
namespace we::geo {
	Point4f::Point4f() : Point4f(Point4f::INVALID) {}
	Point4f::Point4f(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
	
	Point4f::Point4f(const Vector4f& vec) : w(vec.w), x(vec.x), y(vec.y), z(vec.z) {}
	Point4f::Point4f(const Quaternion& quat) : w(quat.w), x(quat.x), y(quat.y), z(quat.z) {}
	
	Vector4f Point4f::from(const Point4f& source) const
	{ return *this - source; }
	
	Vector4f Point4f::to(const Point4f& destination) const
	{ return destination - *this; }
	
	float distance(const Point4f& lhs, const Point4f& rhs)
	{ return std::hypot(lhs.w - rhs.w, std::hypot(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z)); }
	
	// ---- Operators accepting l-values ---- //
	// Comparison
	bool operator== (const Point4f& lhs, const Point4f& rhs)
	{ return lhs.w == rhs.w && lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator!= (const Point4f& lhs, const Point4f& rhs)
	{ return !(lhs == rhs); }
	
	// Lexicographic comparison ensures strict ordering
	bool operator< (const Point4f& lhs, const Point4f& rhs) {
		return lhs.w < rhs.w ||
			(lhs.w == rhs.w && lhs.x < rhs.x) ||
			(lhs.w == rhs.w && lhs.x == rhs.x && lhs.y < rhs.y) ||
			(lhs.w == rhs.w && lhs.x == rhs.x && lhs.y == rhs.y && lhs.z < rhs.z);
	}
	
	bool operator> (const Point4f& lhs, const Point4f& rhs) {
		return lhs.w > rhs.w ||
			(lhs.w == rhs.w && lhs.x > rhs.x) ||
			(lhs.w == rhs.w && lhs.x == rhs.x && lhs.y > rhs.y) ||
			(lhs.w == rhs.w && lhs.x == rhs.x && lhs.y == rhs.y && lhs.z > rhs.z);
	}
	
	bool operator<= (const Point4f& lhs, const Point4f& rhs)
	{ return lhs < rhs || lhs == rhs; }
	
	bool operator>= (const Point4f& lhs, const Point4f& rhs)
	{ return lhs > rhs || lhs == rhs; }
	
	// Arithmetic
	Vector4f operator- (const Point4f& lhs, const Point4f& rhs)
	{ return Vector4f(lhs.w - rhs.w, lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	// Translation
	Point4f operator+ (const Point4f& lhs, const Vector4f& rhs)
	{ return Point4f(lhs.w + rhs.w, lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Point4f operator+ (const Vector4f& lhs, const Point4f& rhs)
	{ return Point4f(lhs.w + rhs.w, lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Point4f operator- (const Point4f& lhs, const Vector4f& rhs)
	{ return Point4f(lhs.w - rhs.w, lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Point4f operator- (const Vector4f& lhs, const Point4f& rhs)
	{ return Point4f(lhs.w - rhs.w, lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	// Scaling
	Point4f operator* (const Point4f& lhs, const Vector4f& rhs)
	{ return Point4f(lhs.w * rhs.w, lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Point4f operator* (const Vector4f& lhs, const Point4f& rhs)
	{ return Point4f(lhs.w * rhs.w, lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Point4f operator/ (const Point4f& lhs, const Vector4f& rhs)
	{ return Point4f(lhs.w / rhs.w, lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	Point4f operator/ (const Vector4f& lhs, const Point4f& rhs)
	{ return Point4f(lhs.w / rhs.w, lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	Point4f operator* (const Point4f& lhs, float rhs)
	{ return Point4f(lhs.w * rhs, lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Point4f operator* (float lhs, const Point4f& rhs)
	{ return Point4f(lhs * rhs.w, lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Point4f operator/ (const Point4f& lhs, float rhs)
	{ return Point4f(lhs.w / rhs, lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Point4f operator/ (float lhs, const Point4f& rhs)
	{ return Point4f(lhs / rhs.w, lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// String
	std::string Point4f::str() const {
		return std::format("({}, {}, {}, {})", this->w, this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Point4f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Point4f Point4f::INVALID{NAN, NAN, NAN, NAN};
	const Point4f Point4f::ZERO{0, 0, 0, 0};
}