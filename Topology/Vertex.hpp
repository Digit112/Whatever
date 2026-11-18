#ifndef WE_TOP_VERTEX
#define WE_TOP_VERTEX

namespace we::top {
	/// Represents a vertex which has a posiition, normal, texture coordinate, and color.
	/// Note the normal can be calculated only by a mesh.
	class Vertex {
	public:
		geo::Point3f xyz; /// Position
		geo::Point2f uv; /// Texture Coordinate
		
		geo::Vector3f normal; /// Vertex normal. Used for certain shading techniques.
		col::RGB color; /// Color. Used for certain shading techniques.
		
		Vertex(
			geo::Point3f xyz = geo::Point3f::INVALID, 
			geo::Point2f uv = geo::Point2f::INVALID,
			col::RGB color = col::RGB{0, 0, 0}
		);
	};
}

#include "Vertex.cpp"

#endif