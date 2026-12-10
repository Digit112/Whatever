#ifndef WE_TOP_VERTEX
#define WE_TOP_VERTEX

namespace we::top {
	/// Represents a vertex which has a posiition, normal, texture coordinate, and color.
	/// Note the normal can be calculated only by a mesh.
	class Vertex {
	public:
		geo::Point3 xyz; /// Position
		geo::Point2 uv; /// Texture Coordinate
		
		geo::Vector3 normal; /// Vertex normal. Used for certain shading techniques.
		col::RGB color; /// Color. Used for certain shading techniques.
		
		Vertex(
			geo::Point3 xyz = geo::Point3::INVALID, 
			geo::Point2 uv = geo::Point2::INVALID,
			col::RGB color = col::RGB{0, 0, 0}
		);
		
		friend Vertex interpolated(const Vertex& lhs, const Vertex& rhs, float t);
	};
}

#include "Vertex.cpp"

#endif