#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <ranges>
#include <stack>
#include <type_traits>
#include <utility>

namespace we::wor {
	class Scene;
	class Node;

	class Light;
	class PointLight;

	class Camera;
	class Model;
}

#include "Scene.hpp"
#include "Node.hpp"

#include "Scene.cpp"
#include "Node.cpp"

#include "Light.hpp"
#include "PointLight.hpp"
#include "PointLight.cpp"

#include "Camera.hpp"
#include "Model.hpp"

