#ifndef WE_WOR_NODE
#define WE_WOR_NODE

#include <memory>
#include <set>

namespace we::wor {
	/// Polymorphic base class of all entities with transforms.
	/// Simple tree implementation.
	/// Parents are guaranteed to outlive their children.
	/// Not thread-safe.
	class Node {
	private:
		Node* parent;
		std::vector<std::unique_ptr<Node>> children;
		
		friend Scene::iterator;
		friend Scene::const_iterator;
		
	public:
		geo::Affine3 transform;
		
		Node();
		Node(const geo::Affine3& transform);
		
		/// Translate this node by the specified offset.
		void translate(geo::Vector3);
		
		/// Scale the basis of this node's transform.
		/// Does not move the node origin.
		void scale(geo::Vector3);
		
		/// Rotate the basis of this node's transform.
		/// Does not move the node origin.
		void rotate(geo::Quaternion);
		
		/// Returns the product of this item's transform with all ancestors'.
		geo::Affine3 get_global_transform() const;
		
		// Node ops
		
		const Node& get_child(size_t index) const;
		Node& get_child(size_t index);
		
		/// Removes the passed entity and returns ownership back to the caller.
		/// Therefore, discarding the result frees the node.
		/// Returns nullptr if the passed node isa not a child of this node.
		std::unique_ptr<Node> remove_child(Node* node);
		
		/// Add a child to this node. Transfers ownership to the new parent.
		/// Returns a non-owning reference to the node.
		Node* add_child(std::unique_ptr<Node> new_child);
		
		/// Set the parent of this node.
		/// Fails if this node lacks a parent.
		void reparent(Node* new_parent);
		
		/// Returns "Node"
		virtual std::string get_type_str() const;
		
		// Virtual destructor.
		virtual ~Node() = default;
	};
}

#endif