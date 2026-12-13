
namespace we::mat {
	class SimpleMaterial : public Material {
	public:
		img::Image<col::RGB>* texture_ptr;

		SimpleMaterial();
		SimpleMaterial(img::Image<col::RGB>* texture_ptr);
	};
}
