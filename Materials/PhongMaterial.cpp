
namespace we::mat {
	PhongMaterial::PhongMaterial(
		img::Image<col::RGB>* diffuse_ptr,
		img::Image<col::L>*   specular_ptr,
		img::Image<col::RGB>* ambient_ptr,
		img::Image<col::XYZ>* normal_ptr
	) : diffuse_ptr(diffuse_ptr), specular_ptr(specular_ptr), ambient_ptr(ambient_ptr), normal_ptr(normal_ptr),
		diffuse_col(255, 255, 255), specular_col(255, 255, 255), ambient_col(255, 255, 255) {}
}
