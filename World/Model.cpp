
namespace we::wor {
	Model::Model(std::shared_ptr<top::TriangleMesh> mesh, std::shared_ptr<img::Image<col::RGB>> diffuse)
		: mesh(mesh), diffuse(diffuse) {}

	std::string Model::get_type_str() const {
		return "Model";
	}
}
