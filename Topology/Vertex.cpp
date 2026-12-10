
namespace we::top {
	Vertex::Vertex(geo::Point3 xyz, geo::Point2 uv, col::RGB color)
		: xyz(xyz), uv(uv), normal(geo::Vector3::INVALID), color(color) {}
	
	Vertex interpolated(const Vertex& lhs, const Vertex& rhs, float t) {
		Vertex result = Vertex(
			geo::lerp(lhs.xyz, rhs.xyz, t),
			geo::lerp(lhs.uv, rhs.uv, t),
			col::lerp(lhs.color, rhs.color, t)
		);
		
		result.normal = geo::lerp(lhs.normal, rhs.normal, t);
		
		return result;
	}
}