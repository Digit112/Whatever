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
			
			RGB(uint8_t r, uint8_t g, uint8_t b) : r(r), g(g), b(b) {}
			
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