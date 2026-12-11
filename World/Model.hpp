#ifndef WE_WOR_MODEL
#define WE_WOR_MODEL

#include <memory>

namespace we::wor {
	/// Represents a containerized mesh with position, scale, and rotation.
	class Model : public Node {
	public:
		std::shared_ptr<top::TriangleMesh> mesh;
		std::shared_ptr<img::Image<RGB>> texture;
		
		Model(std::shared_ptr<top::TriangleMesh> mesh);
		
		/// Returns "Model"
		virtual std::string get_type_str() const;
	};
}

#include "Model.cpp"

#endif