
namespace we::rend {
	FlatScene::FlatScene(const wor::Scene& scene)
		: model_transforms(), models(), light_transforms(), lights(), camera_transforms(), cameras()
	{
		for (auto it = scene.begin(); it != scene.end(); ++it) {
			const wor::Node& node = *it;

			if (const wor::Model* model_ptr = dynamic_cast<const wor::Model*>(&node)) {
				model_transforms.push_back(it.current_global_transform());
				models.push_back(model_ptr);
			}
			else if (const wor::Light* light_ptr = dynamic_cast<const wor::Light*>(&node)) {
				light_transforms.push_back(it.current_global_transform());
				lights.push_back(light_ptr);
			}
			else if (const wor::Camera* camera_ptr = dynamic_cast<const wor::Camera*>(&node)) {
				camera_transforms.push_back(it.current_global_transform());
				cameras.push_back(camera_ptr);
			}
		}
	}
}
