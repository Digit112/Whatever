
namespace we::top {
	TriangleMesh::TriangleMesh(std::vector<Vertex> vertices, std::vector<Triangle> triangles)
		: vertices(vertices), triangles(triangles) {}
	
	void TriangleMesh::write_vertex_normals(VertNormCalcMethod calc_method) {
		std::vector<geo::Vector3> cumul_avgs(vertices.size(), geo::Vector3::ZERO);
		std::vector<float>    cumul_wgts(vertices.size(), 0);
		
		for (Triangle tri: triangles) {
			// Get weights
			float weight_a=0, weight_b=0, weight_c=0;
			switch (calc_method) {
				case VertNormCalcMethod::UNWEIGHTED_AVG: // UNWEIGHTED LINEAR INTERPOLATION OF VERTEX NORMALS.
				weight_a = 1;
				weight_b = 1;
				weight_c = 1;
				break;
				
				case VertNormCalcMethod::AREA_WEIGHTED_AVG: // WEIGHT VERTEX NORMALS ACCORDING TO AREA.
				weight_a = tri.get_area(vertices);
				weight_b = weight_a;
				weight_c = weight_a;
				break;
				
				case VertNormCalcMethod::ANGLE_WEIGHTED_AVG: // WEIGHT VERTEX NORMALS ACCORDING TO INTERIOR ANGLE OF TRIANGLE.
				weight_a = tri.get_interior_angle_at(0, vertices);
				weight_b = tri.get_interior_angle_at(1, vertices);
				weight_c = tri.get_interior_angle_at(2, vertices);
				break;
				
				default:
				assert(false);
			}
			
			// Accumulate weighted normals.
			geo::Vector3 normal = tri.get_normal(vertices);
			cumul_avgs[tri.a] += normal * weight_a;
			cumul_wgts[tri.a] += weight_a;
			
			cumul_avgs[tri.b] += normal * weight_b;
			cumul_wgts[tri.b] += weight_b;
			
			cumul_avgs[tri.c] += normal * weight_c;
			cumul_wgts[tri.c] += weight_c;
		}
		
		// Normalize vectors by sums of weights.
		for (int vert_i = 0; Vertex vert : vertices) {
			if (cumul_wgts[vert_i] > 0) {
				vert.normal = cumul_avgs[vert_i] / cumul_wgts[vert_i];
				vert.normal.normalize();
			}
			else {
				vert.normal = geo::Vector3::INVALID;
			}

			vert_i++;
		}
	}
}