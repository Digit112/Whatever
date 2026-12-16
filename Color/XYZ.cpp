
namespace we::col {
	XYZ::XYZ(RGB other) {
		x = other.r;
		y = other.g;
		z = other.b;
	}
	
	float XYZ::average() const {
		return (x + y + z) / 3.0f;
	}
	
	XYZ lerp(const XYZ& lhs, const XYZ& rhs, float t) {
		return XYZ(
			(uint8_t) ((rhs.x - lhs.x) * t + lhs.x),
			(uint8_t) ((rhs.y - lhs.y) * t + lhs.y),
			(uint8_t) ((rhs.z - lhs.z) * t + lhs.z)
		);
	}

	XYZ lerp(const XYZ& a, const XYZ& b, const XYZ& c, float ta, float tb, float tc, float denominator = 1.0f) {
		return XYZ(
			(uint8_t) ((a.x * ta + b.x * tb + c.x * tc) / denominator),
			(uint8_t) ((a.y * ta + b.y * tb + c.y * tc) / denominator),
			(uint8_t) ((a.z * ta + b.z * tb + c.z * tc) / denominator)
		);
	}
	
	// String
	std::string XYZ::str() const {
		return std::format("({}, {}, {})", this->x, this->y, this->z);
	}
	
	std::ostream& operator<< (std::ostream& os, const XYZ& xyz) {
		return os << xyz.str();
	}
}
