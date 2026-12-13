#include <exception>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace we::rend {
	class FlatScene;
	class Fragment;
	class RenderResult;

	void render(
		RenderResult& result,
		const wor::Scene& scene,
		const wor::Camera& camera,
		bool debug
	);

//	void save(std::string fn);
}

#include "FlatScene.hpp"
#include "FlatScene.cpp"

#include "Fragment.hpp"
#include "RenderResult.hpp"

#include "render.cpp"
