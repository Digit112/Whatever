
namespace we::wor {
	PointLight::PointLight(geo::Affine3 affine, float luminous_intensity, col::RGB color, float radius)
		: Light(affine, luminous_intensity, color), radius(radius) {}
}
