#ifndef WE_TOP_TRIANGLE
#define WE_TOP_TRIANGLE

#include "../Geometry/geometry.hpp"

namespace we::top {
	/// A collection of three indices, each indexing an external array of vertices.
	/// Many functions require passing the vertices array as an argument.
	class Triangle {
	public:
		enum NormCalcMethod {
			/// Interpolate the vertex normals to produce the fragment normal.
			SMOOTH,
			/// Copy the triangle's true normal into the fragment normal.
			FLAT
		};

		/// The ID of a vertex of this triangle.
		uint32_t a;
		uint32_t b;
		uint32_t c;

		/// Whether to interpolate vertex normals (shade smoothly) or use the triangle normal (shade flat).
		NormCalcMethod norm_calc_method = NormCalcMethod::FLAT;

		Triangle() = default;
		Triangle(uint32_t a, uint32_t b, uint32_t c);

		/// Swaps the first and last vertices, reversing the direction of the normal vector.
		void reverse();

		/// Returns the normal.
		/// Vertices are ordered counter-clockwise, so if you curl your right-hand fingers through vertices a -> b -> c, your thumb points in the direction of the normal.
		geo::Vector3 get_normal(const std::vector<Vertex>& vertices) const;
		
		/// Returns the un-orthonormalized tangent-bitangent-normal basis.
		/// The x and y axes represent the directions in object space which, when traveled,
		/// correspond to stepping along the supplied texture's u and v axes.
		geo::Linear3 get_raw_TBN(const std::vector<Vertex>& vertices) const;
		
		/// Returns the orthonormalized tangent-bitangent-normal basis.
		/// unlike get_raw_TBN(), this returns a pure rotation matrix.
		/// Uses gram-schmidt orthonormalization.
		geo::Linear3 get_TBN(const std::vector<Vertex>& vertices) const;

		/// Returns the area of this triangle.
		float get_area(const std::vector<Vertex>& vertices) const;

		/// Returns the interior angle of a given vertex.
		/// Index must be 0, 1, or 2.
		float get_interior_angle_at(int index, const std::vector<Vertex>& vertices) const;

		/// Shorthand for 2pi - get_interior_angle_at()
		float get_exterior_angle_at(int index, const std::vector<Vertex>& vertices) const;
	};
}

#include "Triangle.cpp"

#endif
