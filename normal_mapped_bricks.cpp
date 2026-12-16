#include "whatever.hpp"

#include <chrono>
#include <cstdio>
#include <memory>
#include <numbers>
#include <vector>

using namespace we::col;
using namespace we::img;
using namespace we::geo;
using namespace we::top;
using namespace we::wor;
using namespace we::mat;
using namespace we::rend;

const unsigned int width = 1920*2;
const unsigned int height = 1080*2;
const unsigned int n_frames = 360;

int main() {
	printf("Hello Whatever!\n");

	{ // New Scope
		// UV-unwrapped Cube
		// Requires duplicate verts for correct UV wrapping.
		// Each set will be combined into a triangle strip forming three sides of the cube.
		std::vector<Vertex> verts = {
			// Strip spanning left, bottom, and right faces.
			Vertex(Point3(-1, -1, -1), Point2(0,   0), RGB(85,  85,  85 )),
			Vertex(Point3(-1, -1,  1), Point2(0,   1), RGB(85,  85,  170)),
			Vertex(Point3(-1,  1, -1), Point2(0.5, 0), RGB(85,  170, 85 )),
			Vertex(Point3(-1,  1,  1), Point2(0.5, 1), RGB(85,  170, 170)),
			Vertex(Point3( 1, -1, -1), Point2(0,   1), RGB(170, 85,  85 )),
			Vertex(Point3( 1, -1,  1), Point2(0,   0), RGB(170, 85,  170)),
			Vertex(Point3( 1,  1, -1), Point2(0.5, 1), RGB(170, 170, 85 )),
			Vertex(Point3( 1,  1,  1), Point2(0.5, 0), RGB(170, 170, 170)),

			// Strip spanning front, top, and back faces.
			Vertex(Point3(-1, -1, -1), Point2(0,   0), RGB(0,   0,   0  )),
			Vertex(Point3(-1, -1,  1), Point2(0,   1), RGB(0,   0,   255)),
			Vertex(Point3(-1,  1, -1), Point2(0,   1), RGB(0,   255, 0  )),
			Vertex(Point3(-1,  1,  1), Point2(0,   0), RGB(0,   255, 255)),
			Vertex(Point3( 1, -1, -1), Point2(0.5, 0), RGB(255, 0,   0  )),
			Vertex(Point3( 1, -1,  1), Point2(0.5, 1), RGB(255, 0,   255)),
			Vertex(Point3( 1,  1, -1), Point2(0.5, 1), RGB(255, 255, 0  )),
			Vertex(Point3( 1,  1,  1), Point2(0.5, 0), RGB(255, 255, 255))
		};

		std::vector<Triangle> tris = {
			// Strip spanning left, bottom, and right faces.
			Triangle(1, 3, 2),
			Triangle(0, 1, 2),
			Triangle(0, 2, 6),
			Triangle(0, 6, 4),
			Triangle(4, 6, 7),
			Triangle(4, 7, 5),

			// Strip spanning front, top, and back faces.
			Triangle(8,  12, 9 ),
			Triangle(9,  12, 13),
			Triangle(9,  13, 11),
			Triangle(11, 13, 15),
			Triangle(11, 15, 14),
			Triangle(10, 11, 14)
		};

		// Load textures.
		std::shared_ptr<Image<RGB>> diffuse_texture;
		std::shared_ptr<Image<RGB>> roughness_texture;
		std::shared_ptr<Image<XYZ>> normal_texture;
		try {
			diffuse_texture = std::make_shared<Image<RGB>>(std::move(
				Image<RGB>::from_ppm("./assets/Bricks097_1K-JPG/Bricks097_1K-JPG_Color.ppm")
			));

			roughness_texture = std::make_shared<Image<RGB>>(std::move(
				Image<RGB>::from_ppm("./assets/Bricks097_1K-JPG/Bricks097_1K-JPG_Roughness.ppm")
			));

			normal_texture = std::make_shared<Image<XYZ>>(std::move(
				Image<XYZ>::from_ppm("./assets/Bricks097_1K-JPG/Bricks097_1K-JPG_Normal.ppm")
			));
		}
		catch (const std::exception& e) {
			std::cerr << "Exception: " << e.what() << "\n";
			std::abort();
		}

		// Construct material
		std::shared_ptr<PhongMaterial> material = std::make_shared<PhongMaterial>(std::move(
			PhongMaterial(
				diffuse_texture.get(),
				roughness_texture.get(),
				diffuse_texture.get(),
				nullptr //normal_texture.get()
			)
		));

		// Construct mesh
		std::shared_ptr<TriangleMesh> tmesh = std::make_shared<TriangleMesh>(verts, tris);

		// Construct model, light, and camera nodes.
		std::unique_ptr<Model> model1 = std::make_unique<Model>(tmesh, material);
		model1->transform = Affine3(Vector3(0, 2, 0));

		std::unique_ptr<PointLight> light = std::make_unique<PointLight>(Affine3(Vector3(2, -2, 2)), 30);

		std::unique_ptr<Camera> camera = std::make_unique<Camera>(Affine3(Vector3(0, -4, 0)));

		// Create scene and add children.
		Scene scene;

		Model* model_ptr = dynamic_cast<Model*>(
			scene.root->add_child(std::move(model1))
		);

		Light* light_ptr = dynamic_cast<Light*>(
			scene.root->add_child(std::move(light))
		);

		Camera* camera_ptr = dynamic_cast<Camera*>(
			scene.root->add_child(std::move(camera))
		);

		assert(model_ptr != nullptr);
		assert(light_ptr != nullptr);
		assert(camera_ptr != nullptr);

		// Render
		RenderResult result(width, height);

		auto start = std::chrono::steady_clock::now();
		
		float yaw = 0.0f;
		float pitch = 0.0f;

		for (unsigned int f = 0; f < n_frames; f++) {
			std::cout << "Rendering " << f << "..." << std::endl;

			render(result, scene, *camera_ptr);
			result.save_as_ppm(std::format("out/{:03d}.ppm", f));
			
			yaw += 2*std::numbers::pi / n_frames;
			pitch += 2*std::numbers::pi / n_frames;

			model_ptr->transform.basis() = Linear3::IDENTITY;
			model_ptr->transform.basis().rotate(Quaternion(Vector3::RIGHT, pitch));
			model_ptr->transform.basis().rotate(Quaternion(Vector3::UP, yaw));
		}

		auto end = std::chrono::steady_clock::now();

		std::chrono::duration<double, std::milli> elapsed_ms = end - start;
		double time_seconds = elapsed_ms.count() / 1000;

		std::cout << std::format("Finished in {:.4f}s ({:.2f} fps)", time_seconds, n_frames / time_seconds) << std::endl;

	} // Call Destructors for everything. Subsequent code won't run if there is a segfault here.

	printf("Goodbye!\n");
}
