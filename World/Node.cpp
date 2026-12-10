
namespace we::wor {
	Node::Node()
		: parent(nullptr), children(), transform(geo::Affine3::IDENTITY) {}
	
	Node::Node(const geo::Affine3& transform)
		: parent(nullptr), children(), transform(transform) {}
	
	void Node::translate(geo::Vector3 tra)
	{ transform.translate(tra); }
	
	void Node::scale(geo::Vector3 sca) {
		transform.basis().scale(sca);
	}
	
	void Node::rotate(geo::Quaternion rot) {
		transform.basis().rotate(rot);
	}
	
	geo::Affine3 Node::get_global_transform() const {
		geo::Affine3 result = this->transform;
		Node* current = this->parent;
		
		while (current != nullptr) {
			result = result * current->transform;
			current = current->parent;
		}
		
		assert(!isnan(result));
		return result;
	}
	
	// Node Ops
	
	const Node& Node::get_child(size_t index) const {
		assert(index >= 0);
		assert(index < children.size());
		return *(children[index]);
	}
	
	Node& Node::get_child(size_t index) {
		// assert(index >= 0);
		assert(index < children.size());
		return *(children[index]);
	}
	
	std::unique_ptr<Node> Node::remove_child(Node* node) {
		for (auto it = children.begin(); it != children.end(); it++) {
			std::unique_ptr<Node>& node_i = *it;
			if (node_i.get() == node) {
				node_i->parent = nullptr;
				
				std::unique_ptr<Node> result = std::move(node_i);
				children.erase(it);
				
				return result;
			}
		}
		
		return nullptr;
	}
	
	Node* Node::add_child(std::unique_ptr<Node> new_child) {
		assert(new_child != nullptr);
		assert(new_child.get() != this);
		assert(new_child->parent == nullptr);
		
		new_child->parent = this;
		this->children.push_back(std::move(new_child));
		
		return children.back().get();
	}
	
	void Node::reparent(Node* new_parent) {
		assert(new_parent != nullptr);
		assert(this->parent != nullptr);
		assert(new_parent != this);
		
		std::unique_ptr<Node> removed = this->parent->remove_child(this);
		assert(removed != nullptr);
		
		new_parent->add_child(std::move(removed));
	}
	
	std::string Node::get_type_str() const {
		return "Node";
	}
}