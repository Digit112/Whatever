
namespace we::wor {
	class PointLight : public Light {
	public:
		float radius;

		PointLight(geo::Affine3 affine, float luminous_intensity, col::RGB color = col::RGB(255, 255, 255), float radius = 0);
	};
}
