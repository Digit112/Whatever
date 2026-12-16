
namespace we::col {
	class L {
	public:
		uint8_t l;

		L() : l(0) {}
		L(uint8_t l) : l(l) {}

		/// Interpolate between two XYZs.
		friend L lerp(const L& lhs, const L& rhs, float t);

		/// Interpolate between three colors.
		/// Supply three colors and their weights.
		/// Supply a denominator to divide the final result by.
		friend L lerp(const L& a, const L& b, const L& d, float ta, float tb, float tc, float denominator);
	};
}
