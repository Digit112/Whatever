#ifndef WE_TOP_TRIMESH
#define WE_TOP_TRIMESH

#include <cstdint>
#include <vector>

#include "../Geometry/geometry.hpp"

// Represents an mesh as a list of triangles.
namespace we::top {
	class TriangleMesh {
	public:
		std::vector<Vertex> vertices;
		std::vector<Triangle> triangles;

		TriangleMesh(std::vector<Vertex> vertices, std::vector<Triangle> triangles);
		
		/// Calculates and writes the vertex normals to all the vertices.
		/// Vertices are not guaranteed to have normals. Vertices with no adjacent faces recieve Vector3f::INVALID, vertices whose faces cancel eachother out recieve Vector3f::ZERO. Neither of these situations are common among typical manifold meshes but both must always be accounted for.
		void write_vertex_normals(VertNormCalcMethod calc_method);
	};
}

#include "TriangleMesh.cpp"

#endif