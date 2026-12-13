#ifndef WE_REND_FRAGMENT
#define WE_REND_FRAGMENT

namespace we::rend {
	/// A single fragment contains the information needed to shade a single pixel.
	/// Unlike in other systems, where a single draw call is made with a limited range of textures,
	/// Here, a fragment identifies the model it comes from and material slot from which to determine the textures.
	class Fragment {
	public:
		const wor::Model* model_ptr;
		uint16_t material_id;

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
			const wor::Model* model_ptr,
			uint16_t material_id,
			geo::Point3 xyz,
			geo::Point2 uv,
			geo::Vector3 normal,
			col::RGB color
		);
	};
}

#include "Fragment.cpp"

#endif
