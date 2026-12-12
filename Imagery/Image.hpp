#ifndef WE_IMAGERY_IMAGE
#define WE_IMAGERY_IMAGE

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

		T& operator[] (size_t x, size_t y);
		const T& operator[] (size_t x, size_t y) const;
	};

	template <>
	Image<col::RGB> Image<col::RGB>::from_ppm(std::string fn);
}

#endif
