
namespace we::wor {
	Model::Model(std::shared_ptr<top::TriangleMesh> mesh) : mesh(mesh) {}
	
	std::string Model::get_type_str() const {
		return "Model";
	}
}