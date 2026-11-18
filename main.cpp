#include "Geometry\geometry.hpp"
#include "Topology\topology.hpp"

#include <cstdio>
#include <numbers>
#include <vector>

using namespace we::geo;
using namespace we::top;

int main() {
	printf("Hello Whatever!\n");
	
	// Unit tetrahedron
	std::vector<Vertex> verts = {
		Vertex(Point3f(0, 0, 0)),
		Vertex(Point3f(1, 0, 0)),
		Vertex(Point3f(0, 1, 0)),
		Vertex(Point3f(0, 0, 1))
	};
	
	std::vector<Triangle> tris = {
		Triangle(0, 1, 3),
		Triangle(0, 3, 2),
		Triangle(0, 2, 1),
		Triangle(1, 2, 3)
	};
	
	TriangleMesh tmesh(verts, tris);
	
	Camera camera();
	camera.position = Point3f(-2, -2, 0);
	camera.rotation = Quaternion(Vector3f::UP, -std::numbers::pi / 4);
	
	printf("Goodbye!\n");
}