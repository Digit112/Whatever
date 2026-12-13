
namespace we::mat {
	SimpleMaterial::SimpleMaterial()
		: texture_ptr(nullptr) {}

	SimpleMaterial::SimpleMaterial(img::Image<col::RGB>* texture_ptr)
		: texture_ptr(texture_ptr) {}
}
