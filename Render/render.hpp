#ifndef WE_REND
#define WE_REND

#include "../World/world.hpp"
#include "../Color/color.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace we::rend {
	class Fragment;
	class RenderResult;
	
	void render(
		RenderResult& result,
		const wor::Scene& scene,
		const wor::Camera& camera,
		bool debug
	);
	
	void save(std::string fn);
}

#include "Fragment.hpp"
#include "RenderResult.hpp"

#include "render.cpp"

#endif