
namespace we::top {
	Vertex::Vertex(geo::Point3f xyz, geo::Point2f uv, col::RGB color)
		: xyz(xyz), uv(uv), color(color), normal(geo::Vector3f::INVALID) {}
}