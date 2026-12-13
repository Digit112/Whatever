
namespace we::wor {
	PointLight::PointLIght(Affine3& affine, float power, col::RGB color, float radius)
		: Node(affine), power(power), color(color), radius(radius) {}
}
