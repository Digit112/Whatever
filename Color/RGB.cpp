
namespace we::col {
	RGB::RGB(XYZ other) {
		r = other.x;
		g = other.y;
		b = other.z;
	}
	
	float RGB::average() const {
		return (r + g + b) / 3.0f;
	}
	
	RGB lerp(const RGB& lhs, const RGB& rhs, float t) {
		return RGB(
			(uint8_t) ((rhs.r - lhs.r) * t + lhs.r),
			(uint8_t) ((rhs.g - lhs.g) * t + lhs.g),
			(uint8_t) ((rhs.b - lhs.b) * t + lhs.b)
		);
	}

	RGB lerp(const RGB& a, const RGB& b, const RGB& c, float ta, float tb, float tc, float denominator = 1) {
		return RGB(
			(uint8_t) ((a.r * ta + b.r * tb + c.r * tc) / denominator),
			(uint8_t) ((a.g * ta + b.g * tb + c.g * tc) / denominator),
			(uint8_t) ((a.b * ta + b.b * tb + c.b * tc) / denominator)
		);
	}
	
	// String
	std::string RGB::str() const {
		return std::format("({}, {}, {})", this->r, this->g, this->b);
	}
	
	std::ostream& operator<< (std::ostream& os, const RGB& rgb) {
		return os << rgb.str();
	}

	const RGB RGB::BLACK{0,   0,   0};
	const RGB RGB::WHITE{255, 255, 255};

	const RGB RGB::RED  {255, 0,   0};
	const RGB RGB::GREEN{0,   255, 0};
	const RGB RGB::BLUE {0,   0,   255};

	const RGB RGB::ANSI_BLACK  {0,   0,   0};
	const RGB RGB::ANSI_RED    {170, 0,   0};
	const RGB RGB::ANSI_GREEN  {0,   170, 0};
	const RGB RGB::ANSI_YELLOW {170, 85,  0};
	const RGB RGB::ANSI_BLUE   {0,   0,   170};
	const RGB RGB::ANSI_MAGENTA{170, 0,   170};
	const RGB RGB::ANSI_CYAN   {0,   170, 170};
	const RGB RGB::ANSI_WHITE  {170, 170, 170};

	const RGB RGB::ANSI_BRIGHT_BLACK  {85,  85,  85};
	const RGB RGB::ANSI_BRIGHT_RED    {255, 85,  85};
	const RGB RGB::ANSI_BRIGHT_GREEN  {85,  255, 85};
	const RGB RGB::ANSI_BRIGHT_YELLOW {255, 255, 85};
	const RGB RGB::ANSI_BRIGHT_BLUE   {85,  85,  255};
	const RGB RGB::ANSI_BRIGHT_MAGENTA{255, 85,  255};
	const RGB RGB::ANSI_BRIGHT_CYAN   {85,  255, 255};
	const RGB RGB::ANSI_BRIGHT_WHITE  {255, 255, 255};
}
