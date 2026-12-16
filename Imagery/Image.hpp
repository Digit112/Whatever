namespace we::img {
	template<class T>
	class Image {
	public:
		size_t width;
		size_t height;
		std::vector<T> elements;

		static Image from_ppm(std::string fn) = delete;

		Image();
		Image(size_t width, size_t height);
		
		// Allow explicit interconversion between image subclasses, where an implementation exists.
		template<class otherType>
		Image(const Image<otherType>&) = delete;

		/// Samples the image with UV coordinates. Coordinates are wrapped into the range [0, 1) then scaled.
		// TODO: Add interpolation types.
		T sample(geo::Point2 coord) const;

		T& operator[] (size_t x, size_t y);
		const T& operator[] (size_t x, size_t y) const;

		T& at(size_t x, size_t y);
		const T& at(size_t x, size_t y) const;
	};

	// ---- Interconversion ---- //

	template <> template <>
	Image<col::XYZ>::Image(const Image<col::RGB>& other)
		: Image(other.width, other.height)
	{
		for (size_t x = 0; x < other.width; x++) {
			for (size_t y = 0; y < other.height; y++) {
				at(x, y) = (col::XYZ) other.at(x, y);
			}
		}
	}

	template <> template <>
	Image<col::L  >::Image(const Image<col::RGB>& other)
		: Image(other.width, other.height)
	{
		for (size_t x = 0; x < other.width; x++) {
			for (size_t y = 0; y < other.height; y++) {
				at(x, y) = other.at(x, y).average();
			}
		}
	}

	// ---- Load from file ---- //

	template <>
	Image<col::RGB> Image<col::RGB>::from_ppm(std::string fn);

	template <>
	Image<col::XYZ> Image<col::XYZ>::from_ppm(std::string fn);

	template <>
	Image<col::L> Image<col::L>::from_ppm(std::string fn);
}
