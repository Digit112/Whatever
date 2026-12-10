
namespace we::wor {
	Scene::Scene() : root(std::make_unique<Node>()) {}
	
	// Iterators
	Scene::iterator Scene::begin() {
		return Scene::iterator(root.get());
	}
	
	Scene::iterator Scene::end() {
		return Scene::iterator(nullptr);
	}
	
	Scene::const_iterator Scene::begin() const {
		return Scene::const_iterator(root.get());
	}
	
	Scene::const_iterator Scene::end() const {
		return Scene::const_iterator(nullptr);
	}
}