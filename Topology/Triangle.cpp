
namespace we::top {
	Triangle::Triangle(uint32_t a, uint32_t b, uint32_t c) : a(a), b(b), c(c) {}
	
	void Triangle::reverse()
	{ std::swap(a, c); }
	
	geo::Vector3 Triangle::get_normal(const std::vector<Vertex>& vertices) const {
		return geo::cross(
			vertices[b].xyz - vertices[a].xyz,
			vertices[c].xyz - vertices[a].xyz
		).normalized();
	}
	
	geo::Linear3 Triangle::get_raw_TBN(const std::vector<Vertex>& vertices) const {
		geo::Linear3 result(
			geo::Vector3::ZERO,
			geo::Vector3::ZERO,
			get_normal(vertices)
		);
		
		geo::Vector2 st1 = vertices[b].uv - vertices[a].uv;
		geo::Vector2 st2 = vertices[c].uv - vertices[a].uv;
		
		float det = st1.x*st2.y - st2.x*st1.y;
		
		return result;
	}
	
	geo::Linear3 Triangle::get_TBN(const std::vector<Vertex>& vertices) const {
		return get_raw_TBN(vertices).orthonormalized();
	}
	
	float Triangle::get_area(const std::vector<Vertex>& vertices) const {
		return geo::cross(
			vertices[b].xyz - vertices[a].xyz,
			vertices[c].xyz - vertices[a].xyz
		).mag() / 2;
	}
	
	float Triangle::get_interior_angle_at(int index, const std::vector<Vertex>& vertices) const {
		assert(index == 0 || index == 1 || index == 2);
		
		switch (index) {
			case 0:
			return geo::angle_between(
				vertices[b].xyz - vertices[a].xyz,
				vertices[c].xyz - vertices[a].xyz
			);
			
			case 1:
			return geo::angle_between(
				vertices[a].xyz - vertices[b].xyz,
				vertices[c].xyz - vertices[b].xyz
			);
			
			case 2:
			return geo::angle_between(
				vertices[b].xyz - vertices[c].xyz,
				vertices[a].xyz - vertices[c].xyz
			);
			
			default:
			assert(false);
			return NAN;
		}
	}
	
	float Triangle::get_exterior_angle_at(int index, const std::vector<Vertex>& vertices) const {
		assert(index == 0 || index == 1 || index == 2);
		return 2 * std::numbers::pi - get_interior_angle_at(index, vertices);
	}
}