#include "whatever.hpp"

#include <chrono>
#include <cstdio>
#include <memory>
#include <numbers>
#include <vector>

using namespace we::col;
using namespace we::geo;
using namespace we::top;
using namespace we::wor;
using namespace we::rend;

const unsigned int width = 1920;
const unsigned int height = 1080;
const unsigned int n_frames = 48;

int main() {
	printf("Hello Whatever!\n");
	
	{ // New Scope
		// Unit tetrahedron
		std::vector<Vertex> verts = {
			Vertex(Point3(0, 0, 0), Point2(0, 0), RGB(255, 255, 255)),
			Vertex(Point3(1, 0, 0), Point2(0, 0), RGB(255, 0,   0  )),
			Vertex(Point3(0, 1, 0), Point2(0, 0), RGB(0,   255, 0  )),
			Vertex(Point3(0, 0, 1), Point2(0, 0), RGB(0,   0,   255))
		};
		
		std::vector<Triangle> tris = {
			Triangle(0, 1, 3),
			Triangle(0, 3, 2),
			Triangle(0, 2, 1),
			Triangle(1, 2, 3)
		};
		
		std::shared_ptr<TriangleMesh> tmesh = std::make_shared<TriangleMesh>(verts, tris);
		
		std::unique_ptr<Model> model1 = std::make_unique<Model>(tmesh);
		model1->transform = Affine3(Vector3(0, 2, 0));
		
		std::unique_ptr<Camera> camera = std::make_unique<Camera>(Affine3(Vector3(0, -2, 0.4)));
		
		// Create scene and add children.
		Scene scene;
		
		Model* model_ptr = dynamic_cast<Model*>(
			scene.root->add_child(std::move(model1))
		);
		
		Camera* camera_ptr = dynamic_cast<Camera*>(
			scene.root->add_child(std::move(camera))
		);
		
		assert(model_ptr != nullptr);
		assert(camera_ptr != nullptr);
		
		// Render
		RenderResult result(width, height);
		
		auto start = std::chrono::steady_clock::now();
		
		for (int f = 0; f < 67; f++) {
			std::cout << "Rendering " << f << "..." << std::endl;
			
			render(result, scene, *camera_ptr);
			result.save_as_ppm(std::format("out/{:03d}.ppm", f));
			
			model_ptr->rotate(Quaternion(Vector3::UP, 2*std::numbers::pi / 96));
			model_ptr->rotate(Quaternion(Vector3::RIGHT, 2*std::numbers::pi / 96));
		}
		
		auto end = std::chrono::steady_clock::now();
		
		std::chrono::duration<double, std::milli> elapsed_ms = end - start;
		double time_seconds = elapsed_ms.count() / 1000;
		
		std::cout << std::format("Finished in {:.4f}s ({:.2f} fps)", time_seconds, n_frames / time_seconds) << std::endl;
		
	} // Call Destructors for everything. Subsequent code won't run if there is a segfault here.
	
	printf("Goodbye!\n");
}