
namespace we::col {
	L lerp(const L& lhs, const L& rhs, float t) {
		return L((uint8_t) ((rhs.l - lhs.l) * t + lhs.l));
	}

	L lerp(const L& a, const L& b, const L& c, float ta, float tb, float tc, float denominator = 1.0f) {
		return L((uint8_t) ((a.l * ta + b.l * tb + c.l * tc) / denominator));
	}
}
