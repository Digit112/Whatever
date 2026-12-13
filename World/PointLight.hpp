
namespace we::wor {
	class PointLight : public Light {
	public:
		float radius;

		PointLight(geo::Affine3& affine, float power, col::RGB color = col::RGB(255, 255, 255), float radius = 0);
	};
}
