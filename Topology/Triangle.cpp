
namespace we::top {
	Triangle::Triangle(uint32_t a, uint32_t b, uint32_t c) : a(a), b(b), c(c) {}
	
	void Triangle::reverse()
	{ std::swap(a, c); }
	
	geo::Vector3f Triangle::get_normal(const std::vector<Vertex>& vertices) const {
		return geo::cross(
			vertices[b].xyz - vertices[a].xyz,
			vertices[c].xyz - vertices[a].xyz
		).normalized();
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