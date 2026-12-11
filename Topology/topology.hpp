#ifndef WE_TOP
#define WE_TOP

#include "../Color/color.hpp"

#include <cassert>
#include <cstdint>
#include <numbers>
#include <utility>
#include <vector>

namespace we::top {
	enum class VertNormCalcMethod {
		UNWEIGHTED_AVG,
		AREA_WEIGHTED_AVG,
		ANGLE_WEIGHTED_AVG
	};

	class Vertex;
	class Triangle;
	class TriangleMesh;
}

#include "Vertex.hpp"
#include "Triangle.hpp"
#include "TriangleMesh.hpp"

#endif
