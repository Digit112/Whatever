
namespace we::rend {
	Fragment::Fragment()
		: x(0), y(0), xyz(geo::Point3::INVALID), uv(geo::Point2::INVALID), normal(geo::Vector3::INVALID), color(0, 0, 0) {}
	
	Fragment::Fragment(
		size_t x, size_t y,
		geo::Point3 xyz,
		geo::Point2 uv,
		geo::Vector3 normal,
		col::RGB color
	) : x(x), y(y), xyz(xyz), uv(uv), normal(normal), color(color) {}
}