
namespace we::mat {
	/// Represents a material to be rendered with Phong shading.
	class PhongMaterial : public Material {
	public:
		/// Diffuse reflectivity.
		img::Image<col::RGB>* diffuse_ptr;

		/// Specular reflectivity.
		img::Image<col::RGB>* specular_ptr;

		/// Ambient reflectivity.
		img::Image<col::RGB>* ambient_ptr;

		/// Normal map.
		img::Image<col::XYZ>* normal_ptr;

		/// The diffuse reflectivity which is used in the absence of a texture.
		col::RGB diffuse_col;

		/// The specular reflectivity which is used in the absence of a texture.
		col::RGB specular_col;

		/// The ambient reflectivity which is used the absence of a texture.
		col::RGB ambient_col;

		PhongMaterial(
			img::Image<col::RGB>* diffuse_ptr = nullptr,
			img::Image<col::RGB>* specular_ptr = nullptr,
			img::Image<col::RGB>* ambient_ptr = nullptr,
			img::Image<col::XYZ>* normal_ptr = nullptr
		);
	};
}
