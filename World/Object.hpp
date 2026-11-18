#ifndef WE_WOR_MODEL
#define WE_WOR_MODEL

namespace we::wor {
	/// An object has a position, rotation, and scale.
	class Model : public Object {
	public:
		top::Mesh mesh;
	};
}

#include "Model.cpp"

#endif