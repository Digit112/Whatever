
namespace we::rend {
	Fragment::Fragment()
		: model_ptr(nullptr), material_id(0), xyz(geo::Point3::INVALID), uv(geo::Point2::INVALID), normal(geo::Vector3::INVALID), color(0, 0, 0) {}

	Fragment::Fragment(
		const wor::Model* model_ptr,
		uint16_t material_id,
		geo::Point3 xyz,
		geo::Point2 uv,
		geo::Vector3 normal,
		col::RGB color
	) : model_ptr(model_ptr), material_id(material_id), xyz(xyz), uv(uv), normal(normal), color(color) {}
}
