#ifndef WE_WOR_MODEL
#define WE_WOR_MODEL

namespace we::wor {
	/// Represents a containerized mesh with position, scale, and rotation.
	class Model : public Object {
	public:
		top::TriangleMesh mesh;
	};
}

#include "Model.cpp"

#endif