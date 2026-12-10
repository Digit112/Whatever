#ifndef WE_REND_FRAGMENT
#define WE_REND_FRAGMENT

namespace we::rend {
	class Fragment {
	public:
		/// Coordinates of the pixel in screen space.
		size_t x;
		size_t y;
		
		/// Fragment interpolated global position.
		geo::Point3 xyz;
		
		/// Interpolated UV coordinate.
		geo::Point2 uv;
		
		/// Interpolated normal.
		/// Based on object's normal interpolation settings.
		geo::Vector3 normal;
		
		/// Interpolated color.
		col::RGB color;
		
		Fragment();
		
		Fragment(
			size_t x, size_t y,
			geo::Point3 xyz,
			geo::Point2 uv,
			geo::Vector3 normal,
			col::RGB color
		);
	};
}

#include "Fragment.cpp"

#endif