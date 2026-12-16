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

		/// Samples the image with UV coordinates. Coordinates are wrapped into the range [0, 1) then scaled.
		// TODO: Add interpolation types.
		T sample(geo::Point2 coord) const;

		T& operator[] (size_t x, size_t y);
		const T& operator[] (size_t x, size_t y) const;

		T& at(size_t x, size_t y);
		const T& at(size_t x, size_t y) const;
	};

	template <>
	Image<col::RGB> Image<col::RGB>::from_ppm(std::string fn);

	template <>
	Image<col::XYZ> Image<col::XYZ>::from_ppm(std::string fn);

	template <>
	Image<col::L> Image<col::L>::from_ppm(std::string fn);
}
