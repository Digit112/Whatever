
namespace we::rend {
	RenderResult::RenderResult(unsigned int width, unsigned int height)
		: width(width), height(height), data(width*height) {}
	
	void RenderResult::save_as_ppm(std::string fn) const {
		std::ofstream fout(fn, std::ios::binary);
		
		if (!fout.is_open())
			throw std::runtime_error("Can't open file.");
		
		fout << "P6 " << width << ' ' << height << " 255\n";
		
		for (col::RGB rgb : data)
			fout << rgb.r << rgb.g << rgb.b;
		
		if (!fout)
			throw std::runtime_error("Error writing PPM data.");
	}
	
	col::RGB RenderResult::operator[] (unsigned int x, unsigned int y) const {
		return data[y*width + x];
	}
	
	col::RGB& RenderResult::operator[] (unsigned int x, unsigned int y) {
		return data[y*width + x];
	}
	
	// Alternatives to indexing operator.
	col::RGB RenderResult::at(unsigned int x, unsigned int y) const {
		return data[y*width + x];
	}
	
	col::RGB& RenderResult::at(unsigned int x, unsigned int y) {
		return data[y*width + x];
	}
	
	// Debug
	void RenderResult::generate_debug_texture() {
		for (unsigned int x = 0; x < width; x++) {
			for (unsigned int y = 0; y < height; y++) {
				at(x, y) = we::col::RGB(
					(float) x / width * 255,
					(float) y / height * 255,
					0
				);
			}
		}
	}
}