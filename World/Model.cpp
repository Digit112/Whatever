
namespace we::wor {
	Model::Model(std::shared_ptr<top::TriangleMesh> mesh, std::shared_ptr<mat::Material> material_ptr)
		: mesh(mesh), material_ptrs(1, material_ptr) {}

	std::string Model::get_type_str() const {
		return "Model";
	}
}
