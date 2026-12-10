
namespace we::wor {
	Camera::Camera(float fov, float aspect_ratio, float near, float far)
		: Node(), fov(fov), aspect_ratio(aspect_ratio), near(near), far(far)
	{
		assert(aspect_ratio != 0);
	}
	
	Camera::Camera(
		const geo::Affine3& transform,
		float fov, float aspect_ratio, float near, float far
	) : Node(transform), fov(fov), aspect_ratio(aspect_ratio), near(near), far(far)
	{
		assert(aspect_ratio != 0);
	}
	
	geo::Projective3 Camera::get_projection_matrix() const {
		float right = std::tan(fov / 2.0f) * near;
		float top = right / aspect_ratio;
		return geo::Projective3(
			-right, right, near, far, -top, top
		);
	}
	
	geo::Affine3 Camera::get_view_matrix() const {
		geo::Affine3 result = get_global_transform().inverted();
		assert(!isnan(result));
		return result;
	}
	
	std::string Camera::get_type_str() const {
		return "Camera";
	}
}