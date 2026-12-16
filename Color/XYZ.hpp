
namespace we {
	namespace col {
		/// A 24-bit representation of a vector as a triplet of unsigned 8-bit integers.
		/// The encoding and conversion to a full vector are not specified.
		class XYZ {
		public:
			uint8_t x;
			uint8_t y;
			uint8_t z;

			XYZ() : x(0), y(0), z(0) {}
			XYZ(uint8_t x, uint8_t y, uint8_t z) : x(x), y(y), z(z) {}
			
			explicit XYZ(RGB other);
			
			/// Gets the average of the three channels from 0 to 255.
			float average() const;

			/// Interpolate between two XYZs.
			friend XYZ lerp(const XYZ& lhs, const XYZ& rhs, float t);

			/// Interpolate between three colors.
			/// Supply three colors and their weights.
			/// Supply a denominator to divide the final result by.
			friend XYZ lerp(const XYZ& a, const XYZ& b, const XYZ& d, float ta, float tb, float tc, float denominator);
		
			// Strings.
			/// Obtain string representation.
			std::string str() const;
			friend std::ostream& operator<< (std::ostream& os, const XYZ& xyz);
		};
	}
}
