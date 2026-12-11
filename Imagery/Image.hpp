
namespace we::img {
	template<class T>
	class Image {
	public:
		size_t width;
		size_t height;
		std::vector<T> elements;

		Image();
		Image(size_t width, size_t height);

		T& operator[] (size_t x, size_t y);
		const T& operator[] (size_t x, size_t y) const;
	};
}
