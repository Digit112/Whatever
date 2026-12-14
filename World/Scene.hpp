#ifndef WE_WOR_SCENE
#define WE_WOR_SCENE

namespace we::wor {
	class Scene {
	public:
		std::unique_ptr<Node> root;

		/// The ambient luminance/emission from all surfaces.
		/// Used to fix the uncanniness caused by the lack of indirect lighting.
		float ambient_luminance = 35.0f;

		/// Smoothing factor used to prevent sharp boundaries where luminance exceeds maximum and has to be capped.
		float luminance_smooth_k = 10.0f;

		/// The luminance of the monitor being displayed on in nits, used to tune the output.
		/// Incrasing this causes renders to appear dimmer.
		/// Since this value is unknown to the developer, consider allowing the user to adjust this.
		float max_luminance = 350.0f;

		Scene();

		// Iterator implementation.
		template <bool IsConst>
		class Iterator {
		public:
			using iterator_category = std::forward_iterator_tag;
			using iterator_concept  = std::forward_iterator_tag;
			using value_type        = Node;
			using difference_type   = std::ptrdiff_t;
			using pointer           = std::conditional_t<IsConst, const Node*, Node*>;
			using reference         = std::conditional_t<IsConst, const Node&, Node&>;

		private:
			using NodePtrVec = std::vector<std::unique_ptr<Node>>;
			using NodePtrIt  = std::conditional_t<IsConst, NodePtrVec::const_iterator, NodePtrVec::iterator>;
			using NodePtrItStack = std::stack<NodePtrIt>;

			NodePtrItStack itr_stack; // state.
			NodePtrItStack end_stack;

			std::stack<geo::Affine3> trans_stack; // Cumulative global transforms.

			friend class Scene;

			template <bool OtherConst>
			friend class Iterator;

			reference get_top_node() {
				return **(itr_stack.top());
			}

			explicit Iterator(pointer last) noexcept {
				if (last == nullptr) return;

				itr_stack.push(last->children.begin());
				end_stack.push(last->children.end());
				trans_stack.push(last->transform);

				if (itr_stack.top() != end_stack.top()) {
					trans_stack.push(get_top_node().transform);

					while (get_top_node().children.size() != 0) {
						end_stack.push(get_top_node().children.end());
						itr_stack.push(get_top_node().children.begin());
						trans_stack.push(get_top_node().transform * trans_stack.top());
					}
				}
			}

		public:
			Iterator() noexcept = default;

			Iterator(const Iterator<!IsConst>& other) noexcept
				requires IsConst
				: itr_stack(other.itr_stack), end_stack(other.end_stack) {}

			reference operator*() noexcept {
				return get_top_node();
			}

			pointer operator->() noexcept {
				return std::addressof(get_top_node());
			}

			Iterator& operator++() noexcept {
				assert(itr_stack.size() == end_stack.size());
				assert(trans_stack.size() == end_stack.size() + 1);

				// TODO: Unnecessary since it handles a case where behavior is undefined.
				// Remove if a performance benefit for doing so manifests.
				if (itr_stack.empty()) return *this;

				itr_stack.top()++;

				if (itr_stack.top() == end_stack.top()) {
					// Return Parent
					itr_stack.pop();
					end_stack.pop();

					// Revert to parent global transform.
					trans_stack.pop();
				}
				else {
					// Recalc new global transform.
					assert(trans_stack.size() > 1);
					trans_stack.pop();
					trans_stack.push(get_top_node().transform * trans_stack.top());

					// Return sibling/niece
					// Return leftmost descendent of sibling first.
					while (get_top_node().children.size() != 0) {
						end_stack.push(get_top_node().children.end());
						itr_stack.push(get_top_node().children.begin());
						trans_stack.push(get_top_node().transform * trans_stack.top());
					}
				}

				return *this;
			}

			Iterator operator++(int) noexcept {
				Iterator tmp = *this;
				++(*this);
				return tmp;
			}

			const geo::Affine3& current_global_transform() noexcept {
				return trans_stack.top();
			}

			template <bool OtherConst>
			friend bool operator==(const Iterator& lhs, const Iterator<OtherConst>& rhs) noexcept {
				return lhs.itr_stack == rhs.itr_stack;
			}
		};

		using iterator       = Iterator<false>;
		using const_iterator = Iterator<true>;

		iterator begin();
		iterator end();

		const_iterator begin() const;
		const_iterator end() const;
	};
}

#endif
