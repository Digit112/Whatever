#ifndef WE_WOR_CAMERA
#define WE_WOR_CAMERA

namespace we::wor {
	class Camera : public Node {
	public:
		/// Horizontal field of view, in radians.
		float fov;
		
		/// Width divided by height.
		float aspect_ratio;
		
		float near;
		float far;
		
		/// Default fov is 60 degrees.
		Camera(
			float fov = std::numbers::pi / 3, float aspect_ratio = 16.0f/9.0f,
			float near = 0.05, float far = 1000
		);
		
		Camera(
			const geo::Affine3& transform,
			float fov = std::numbers::pi / 3, float aspect_ratio = 16.0f/9.0f,
			float near = 0.001, float far = 1000
		);
		
		geo::Projective3 get_projection_matrix() const;
		geo::Affine3 get_view_matrix() const;
		
		/// Returns "Camera"
		virtual std::string get_type_str() const;
	};
}

#include "Camera.cpp"

#endif