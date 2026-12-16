
namespace we::img {
	template<class T>
	Image<T>::Image()
		: width(0), height(0), elements() {}

	template<class T>
	Image<T>::Image(size_t width, size_t height)
		: width(width), height(height), elements(width*height) {}

	template<class T>
	T Image<T>::sample(geo::Point2 coord) const {
		return at(
			(size_t) ((coord.x - std::floor(coord.x)) * width),
			(size_t) ((coord.y - std::floor(coord.y)) * height)
		);
	}

	template<class T>
	T& Image<T>::operator[] (size_t x, size_t y)
	{ return elements[y*width+x]; }

	template<class T>
	const T& Image<T>::operator[] (size_t x, size_t y) const
	{ return elements[y*width+x]; }

	template<class T>
	T& Image<T>::at(size_t x, size_t y)
	{ return (*this)[x, y]; }

	template<class T>
	const T& Image<T>::at(size_t x, size_t y) const
	{ return (*this)[x, y]; }

	template <>
	Image<col::XYZ> Image<col::XYZ>::from_ppm(std::string fn) {
		return Image<col::XYZ>(Image<col::RGB>::from_ppm(fn));
	}

	template <>
	Image<col::RGB> Image<col::RGB>::from_ppm(std::string fn) {
		std::ifstream fin(fn, std::ios_base::binary);

		if (!fin.is_open())
			throw std::runtime_error("File could not be opened.");

		// Netpbm header buffers
		char p_type[2];
		char dec_width[11];
		char dec_height[11];
		char dec_max_col[6];

		try {
			fin.read(p_type, 2);

			if (p_type[0] != 'P' || p_type[1] != '6')
				throw std::runtime_error("File is not a valid netpbm P6 file.");

			// -------- Width ------- //

			// Read off all the whitespace.
			do { fin.read(&dec_width[0], 1); }
			while (std::isspace(dec_width[0]) && !fin.eof());

			// Read width.
			int dec_width_i = 1;
			do {
				fin.read(&dec_width[dec_width_i], 1);
				++dec_width_i;
			}
			while (dec_width_i < 11 && !std::isspace(dec_width[dec_width_i-1]) && !fin.eof());

			// Last character read must be whitespace.
			if (!std::isspace(dec_width[dec_width_i-1]))
				throw std::runtime_error("File is not a valid netpbm P6 file.");

			// Write null-terminating character.
			dec_width[dec_width_i-1] = '\0';

			// -------- Height ------- //

			// Read off all the whitespace.
			do { fin.read(&dec_height[0], 1); }
			while (std::isspace(dec_height[0]) && !fin.eof());

			// Read height
			int dec_height_i = 1;
			do {
				fin.read(&dec_height[dec_height_i], 1);
				++dec_height_i;
			}
			while (dec_height_i < 11 && !std::isspace(dec_height[dec_height_i-1]) && !fin.eof());

			// Last character read must be whitespace.
			if (!std::isspace(dec_height[dec_height_i-1]))
				throw std::runtime_error("File is not a valid netpbm P6 file.");

			// Write null-terminating character.
			dec_height[dec_height_i-1] = '\0';

			// -------- Max Color Value ------- //

			// Read off all the whitespace.
			do { fin.read(&dec_max_col[0], 1); }
			while (std::isspace(dec_max_col[0]) && !fin.eof());

			// Read width.
			int dec_max_col_i = 1;
			do {
				fin.read(&dec_max_col[dec_max_col_i], 1);
				++dec_max_col_i;
			}
			while (dec_max_col_i < 6 && !std::isspace(dec_max_col[dec_max_col_i-1]) && !fin.eof());

			// Last character read must be whitespace.
			if (!std::isspace(dec_max_col[dec_max_col_i-1]))
				throw std::runtime_error("File is not a valid netpbm P6 file.");

			// Write null-terminating character.
			dec_max_col[dec_max_col_i-1] = '\0';
		}
		catch (const std::ios_base::failure& err) {
			throw std::runtime_error("File is not a valid netpbm P6 file.");
		}

		if (fin.eof())
			throw std::runtime_error("File is not a valid netpbm P6 file. Reading stopped before the header was complete.");

		// Convert Values
		size_t img_width, img_height, max_col;
		try {
			img_width = std::stoi(dec_width);
			img_height = std::stoi(dec_height);
			max_col = std::stoi(dec_max_col);
		}
		catch (const std::invalid_argument& err) {
			throw std::runtime_error("File is not a valid netpbm P6 file. Invalid header values.");
		}
		catch (const std::out_of_range& err) {
			throw std::runtime_error("File is not a valid netpbm P6 file. Header values are out of range.");
		}

		if (max_col > 255) {
			throw std::runtime_error("16-bit color depth is unsupported.");
		}
		else if (max_col < 255) {
			throw std::runtime_error("Color depth must be 8-bit (255). Others are not supported.");
		}

		Image<col::RGB> result(img_width, img_height);

		try {
			size_t img_size_bytes = img_width*img_height*3;
			//std::cout << img_width << ", " << img_height << ", " << max_col << ", " << img_size_bytes << std::endl;

			fin.read(reinterpret_cast<char*>(result.elements.data()), img_size_bytes);
			std::cout << fin.eof() << std::endl;
		}
		catch (const std::ios_base::failure& err) {
			throw std::runtime_error("File is not a valid netpbm P6 file. Encountered an error while reading bytes.");
		}

		return result;
	}
}
