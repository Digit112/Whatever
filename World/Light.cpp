
namespace we::wor {
	Light::Light(geo::Affine3 affine, float luminous_intensity, col::RGB color)
		: Node(affine), luminous_intensity(luminous_intensity), color(color) {}

	std::string Light::get_type_str() const {
		return "Light";
	}
}
