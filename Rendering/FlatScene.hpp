
namespace we::rend {
	/// A non-hierarchical representation of the scene, including only nodes which are necessary for rendering.
	/// This class is an intermediary product of the rendering process.
	class FlatScene {
	public:
		std::vector<geo::Affine3> model_transforms;
		std::vector<const wor::Model*> models;

		std::vector<geo::Affine3> light_transforms;
		std::vector<const wor::Light*> lights;

		std::vector<geo::Affine3> camera_transforms;
		std::vector<const wor::Camera*> cameras;

		FlatScene(const wor::Scene& scene);
	};
}
