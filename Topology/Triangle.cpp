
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

		float s1 = vertices[b].uv.x - vertices[a].uv.x;
		float t1 = vertices[b].uv.y - vertices[a].uv.y;
		float s2 = vertices[c].uv.x - vertices[a].uv.x;
		float t2 = vertices[c].uv.y - vertices[a].uv.y;

		float det = 1.0f / (s1*t2 - s2*t1);

		geo::Vector3 E1 = vertices[b].xyz - vertices[a].xyz;
		geo::Vector3 E2 = vertices[c].xyz - vertices[a].xyz;

		result.x() = geo::Vector3(
			 t2*E1.x - t1*E2.x,  t2*E1.y - t1*E2.y,  t2*E1.z - t1*E2.z
		) * det;

		result.y() = geo::Vector3(
			-s2*E1.x + s1*E2.x, -s2*E1.y + s1*E2.y, -s2*E1.z + s1*E2.z
		) * det;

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
