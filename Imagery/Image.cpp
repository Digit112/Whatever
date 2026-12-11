
namespace we::img {
	template<class T>
	Image<T>::Image()
		: width(0), height(0), elements() {}

	template<class T>
	Image<T>::Image(size_t width, size_t height)
		: width(width), height(height), elements(width*height) {}

	template<class T>
	T& Image<T>::operator[] (size_t x, size_t y) {
		return elements[y*width+x];
	}

	template<class T>
	const T& Image<T>::operator[] (size_t x, size_t y) const {
		return elements[y*width+x];
	}
}
