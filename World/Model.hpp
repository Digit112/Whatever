#ifndef WE_WOR_MODEL
#define WE_WOR_MODEL

#include <memory>

namespace we::wor {
	/// Represents a containerized mesh with position, scale, and rotation.
	class Model : public Node {
	public:
		std::shared_ptr<top::TriangleMesh> mesh;
//		std::shared_ptr<img::Image<col::RGB>> diffuse;
		std::vector<std::shared_ptr<mat::Material>> material_ptrs;

		Model(std::shared_ptr<top::TriangleMesh> mesh, std::shared_ptr<mat::Material> material_ptr = nullptr);

		/// Returns "Model"
		virtual std::string get_type_str() const;

		static constexpr uint16_t NO_MATERIAL = 0xFFFF;
	};
}

#include "Model.cpp"

#endif
