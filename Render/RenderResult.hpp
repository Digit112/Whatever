#ifndef WE_REND_RENDERRESULT
#define WE_REND_RENDERRESULT

namespace we::rend {
	class RenderResult {
	public:
		const unsigned int width;
		const unsigned int height;
		
		std::vector<col::RGB> data;
		
		RenderResult(unsigned int width, unsigned int height);
		void save_as_ppm(std::string fn) const;
		
		col::RGB operator[] (unsigned int x, unsigned int y) const;
		col::RGB& operator[] (unsigned int x, unsigned int y);
		
		col::RGB at(unsigned int x, unsigned int y) const;
		col::RGB& at(unsigned int x, unsigned int y);
		
		// Debugging
		void generate_debug_texture();
	};
}

#include "RenderResult.cpp"

#endif