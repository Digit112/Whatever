
// TODO: Implement r-value variants.
namespace we::geo {
	Point3f::Point3f() : Point3f(Point3f::INVALID) {}
	Point3f::Point3f(float x, float y, float z) : x(x), y(y), z(z) {}
	
	Point3f::Point3f(const Vector3f& vec) : x(vec.x), y(vec.y), z(vec.z) {}
	
	// ---- //
	Vector3f Point3f::from(const Point3f& source) const
	{ return *this - source; }
	
	Vector3f Point3f::to(const Point3f& destination) const
	{ return destination - *this; }
	
	// Rotation
	void Point3f::rotate(const Vector3f& axis, float theta) {
		Quaternion R(axis, theta);
		Quaternion V(0, this->x, this->y, this->z);
		Quaternion result = R * V * ~R;
		
		this->x = result.x;
		this->y = result.y;
		this->z = result.z;
	}
	
	Point3f Point3f::rotated(const Vector3f& axis, float theta) const&
	{ return std::move(Point3f(*this)).rotated(axis, theta); }
	
	Point3f Point3f::rotated(const Vector3f& axis, float theta) &&
	{ this->rotate(axis, theta); return *this; }
	
	// ---- //
	float distance(const Point3f& lhs, const Point3f& rhs)
	{ return std::hypot(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	// ---- Operators accepting l-values ---- //
	// Comparison
	bool operator== (const Point3f& lhs, const Point3f& rhs)
	{ return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z; }
	
	bool operator!= (const Point3f& lhs, const Point3f& rhs)
	{ return !(lhs == rhs); }
	
	// Lexicographic comparison ensures strict ordering
	bool operator< (const Point3f& lhs, const Point3f& rhs)
	{ return lhs.x < rhs.x || (lhs.x == rhs.x && lhs.y < rhs.y) || (lhs.x == rhs.x && lhs.y == rhs.y && lhs.z < rhs.z); }
	
	bool operator> (const Point3f& lhs, const Point3f& rhs)
	{ return lhs.x > rhs.x || (lhs.x == rhs.x && lhs.y > rhs.y) || (lhs.x == rhs.x && lhs.y == rhs.y && lhs.z > rhs.z); }
	
	bool operator<= (const Point3f& lhs, const Point3f& rhs)
	{ return lhs < rhs || lhs == rhs; }
	
	bool operator>= (const Point3f& lhs, const Point3f& rhs)
	{ return lhs > rhs || lhs == rhs; }
	
	// Arithmetic
	Vector3f operator- (const Point3f& lhs, const Point3f& rhs)
	{ return Vector3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	// Translation
	Point3f operator+ (const Point3f& lhs, const Vector3f& rhs)
	{ return Point3f(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Point3f operator+ (const Vector3f& lhs, const Point3f& rhs)
	{ return Point3f(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z); }
	
	Point3f operator- (const Point3f& lhs, const Vector3f& rhs)
	{ return Point3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	Point3f operator- (const Vector3f& lhs, const Point3f& rhs)
	{ return Point3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z); }
	
	// Scaling
	Point3f operator* (const Point3f& lhs, const Vector3f& rhs)
	{ return Point3f(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Point3f operator* (const Vector3f& lhs, const Point3f& rhs)
	{ return Point3f(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z); }
	
	Point3f operator/ (const Point3f& lhs, const Vector3f& rhs)
	{ return Point3f(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	Point3f operator/ (const Vector3f& lhs, const Point3f& rhs)
	{ return Point3f(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z); }
	
	Point3f operator* (const Point3f& lhs, float rhs)
	{ return Point3f(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs); }
	
	Point3f operator* (float lhs, const Point3f& rhs)
	{ return Point3f(lhs * rhs.x, lhs * rhs.y, lhs * rhs.z); }
	
	Point3f operator/ (const Point3f& lhs, float rhs)
	{ return Point3f(lhs.x / rhs, lhs.y / rhs, lhs.z / rhs); }
	
	Point3f operator/ (float lhs, const Point3f& rhs)
	{ return Point3f(lhs / rhs.x, lhs / rhs.y, lhs / rhs.z); }
	
	// String
	std::string Point3f::str() const {
		return std::format("({}, {}, {})", this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const Point3f& vec) {
		return os << vec.str();
	}
	
	// ---- Consts ---- //
	const Point3f Point3f::INVALID{NAN, NAN, NAN};
	const Point3f Point3f::ZERO{0, 0, 0};
}