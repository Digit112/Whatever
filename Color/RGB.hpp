#ifndef WE_COL_RGB
#define WE_COL_RGB

#include <cstdint>

namespace we {
	namespace col {
		class RGB {
		public:
			uint8_t r;
			uint8_t g;
			uint8_t b;
			
			RGB() : r(0), g(0), b(0) {}
			RGB(uint8_t r, uint8_t g, uint8_t b) : r(r), g(g), b(b) {}
			
			/// Interpolate between two colors
			friend RGB lerp(const RGB& lhs, const RGB& rhs, float t);
			
			/// Interpolate between three colors.
			/// Supply three colors and their weights.
			/// Supply a denominator to divide the final result by.
			friend RGB lerp(const RGB& a, const RGB& b, const RGB& d, float ta, float tb, float tc, float denominator);
			
			// RGB defs
			static const RGB BLACK;
			static const RGB WHITE;

			static const RGB RED;
			static const RGB GREEN;
			static const RGB BLUE;

			static const RGB ANSI_BLACK;
			static const RGB ANSI_RED;
			static const RGB ANSI_GREEN;
			static const RGB ANSI_YELLOW;
			static const RGB ANSI_BLUE;
			static const RGB ANSI_MAGENTA;
			static const RGB ANSI_CYAN;
			static const RGB ANSI_WHITE;

			static const RGB ANSI_BRIGHT_BLACK;
			static const RGB ANSI_BRIGHT_RED;
			static const RGB ANSI_BRIGHT_GREEN;
			static const RGB ANSI_BRIGHT_YELLOW;
			static const RGB ANSI_BRIGHT_BLUE;
			static const RGB ANSI_BRIGHT_MAGENTA;
			static const RGB ANSI_BRIGHT_CYAN;
			static const RGB ANSI_BRIGHT_WHITE;
		};
	}
}

#include "RGB.cpp"

#endif