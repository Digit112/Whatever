
namespace we::rend {
	void render(
		RenderResult& result,
		const wor::Scene& scene,
		const wor::Camera& camera,
		bool debug = false
	) {
		//std::cout << "Rendering..." << std::endl;

		size_t width  = result.width;
		size_t height = result.height;

		// Get projection matrix.
		geo::Projective3 proj_view = camera.get_projection_matrix() * camera.get_view_matrix();

		std::vector<Fragment> fragment_buffer(width*height);
		std::vector<float> depth_buffer(width*height, 0);

		// Reduces away all objects not used for rendering and calculates all objects' global transforms.
		FlatScene flat_scene(scene);

		// Iterate over nodes.
		//std::cout << "Enumerating Objects..." << std::endl;
		for (size_t model_i = 0; model_i < flat_scene.models.size(); ++model_i) {
			const wor::Model& model = *flat_scene.models[model_i];
			const geo::Affine3& model_transform = flat_scene.model_transforms[model_i];

			// -------- Project Vertices -------- //

			std::vector<geo::Point4> projected;
			geo::Projective3 proj_view_model = proj_view * model_transform;

			for (const top::Vertex vert : model.mesh->vertices) {
				//std::cout << proj_view_model << " * " << vert.xyz << " = " << proj_view_model * vert.xyz << std::endl;
				projected.push_back(proj_view_model * vert.xyz);
			}

			// std::cout << "Projected Verts: " << std::endl;
			// for (const geo::Point4& point : projected) {
				// std::cout << point << std::endl;
			// }

			// Ping-pong buffers.
			geo::Point4 clip_proj_buff[9];
			geo::Point4 clip_proj_temp_buff[9];

			top::Vertex clip_vert_buff[9];
			top::Vertex clip_vert_temp_buff[9];

			int num_clip_verts = 3;
			for (const top::Triangle tri : model.mesh->triangles) {
				std::cout << "Triangle: " << tri.a << ", " << tri.b << ", " << tri.c << std::endl;
				//std::cout << "Points: " << projected[tri.a] << ", " << projected[tri.b] << ", " << projected[tri.c] << std::endl;

				// -------- Culling -------- //

				// Cull triangles intersecting the near plane.
				// TODO: Delete
				if (projected[tri.a].y >= 1) continue;
				if (projected[tri.b].y >= 1) continue;
				if (projected[tri.c].y >= 1) continue;

				//std::cout << "Culling Complete" << std::endl;

				// -------- Clipping -------- //

				// Load the triangle into the clip buffer.
				clip_vert_buff[0] = model.mesh->vertices[tri.a];
				clip_vert_buff[1] = model.mesh->vertices[tri.b];
				clip_vert_buff[2] = model.mesh->vertices[tri.c];

				//std::cout << "Tri Vert Indices: "  << tri.a <<  ", "  << tri.b << ", " << tri.c << std::endl;
				//std::cout << "Loaded Clip Verts: " << clip_vert_buff[0].xyz << ", " << clip_vert_buff[1].xyz << ", " << clip_vert_buff[2].xyz << std::endl;

				clip_proj_buff[0] = projected[tri.a];
				clip_proj_buff[1] = projected[tri.b];
				clip_proj_buff[2] = projected[tri.c];

				//std::cout << "Loaded: " << clip_vert_buff[0].xyz << ", " << clip_vert_buff[1].xyz << ", " << clip_vert_buff[2].xyz << std::endl;
				//std::cout << "Loaded Projected: " << clip_proj_buff[0] << ", " << clip_proj_buff[1] << ", " << clip_proj_buff[2] << std::endl;

				// TODO: Clip correctly (implement)
				// Set up ping-pong buffer pointers.
				geo::Point4 (*clip_proj_in_buff)[9] = &clip_proj_buff;
				geo::Point4 (*clip_proj_out_buff)[9] = &clip_proj_temp_buff;

				top::Vertex (*clip_vert_in_buff)[9] = &clip_vert_buff;
				top::Vertex (*clip_vert_out_buff)[9] = &clip_vert_temp_buff;

				num_clip_verts = 3;

				for (int i = 0; i < 6; i++) {
					// Implement Sutherland–Hodgman algorithm
					// Intersect all edges in "in" with a plane, output to "out"

					// We always write to clip_vert_buff & clip_proj_buff last.
					std::swap(clip_proj_in_buff, clip_proj_out_buff);
					std::swap(clip_vert_in_buff, clip_vert_out_buff);
				}

				// Convert all projected vertices to normalized device coordinates.
				for (int i = 0; i < num_clip_verts; i++) {
					clip_proj_buff[i].x /= clip_proj_buff[i].w;
					clip_proj_buff[i].y /= clip_proj_buff[i].w;
					clip_proj_buff[i].z /= clip_proj_buff[i].w;
				}

				// -------- Fragment Generation -------- //

				// Multiplier to get into screen space from flattened NDC space.
				geo::Vector2 sp_delta(width / 2.0f, height / -2.0f);

				geo::Rect2 screen_bounds(geo::Point2(0, 0), geo::Vector2(width, height));

				// Iterate over the triangle shards.
				for (int i = 0; i < num_clip_verts - 2; i++) {
					//std::cout << "  Shard: 0, " << i+1 << ", " << i+2 << std::endl;

					// TODO: Triangulating the clip verts should arguably be more clever.
					// Get the verts of a triangle.
					top::Vertex a = clip_vert_buff[0  ];
					top::Vertex b = clip_vert_buff[i+1];
					top::Vertex c = clip_vert_buff[i+2];

					geo::Point4 proj_a = clip_proj_buff[0  ];
					geo::Point4 proj_b = clip_proj_buff[i+1];
					geo::Point4 proj_c = clip_proj_buff[i+2];

					// Get the screen-space vertices of the triangle.
					geo::Point2 sp_a = (geo::Vector2(1, -1) + proj_a.xz()) * sp_delta;
					geo::Point2 sp_b = (geo::Vector2(1, -1) + proj_b.xz()) * sp_delta;
					geo::Point2 sp_c = (geo::Vector2(1, -1) + proj_c.xz()) * sp_delta;

					//std::cout << "  Have Flat NDC Coords: " << proj_a.xz() << ", " << proj_b.xz() << ", " << proj_c.xz() << std::endl;
					//std::cout << "  Have SP Coords: " << sp_a << ", " << sp_b << ", " << sp_c << std::endl;

					// Area of the triangle in screen-space pixels.
					float tri_shard_sarea = cross(sp_b - sp_a, sp_c - sp_a);

					//std::cout << "  Shard signed area: " << tri_shard_sarea << std::endl;

					// If the shard is too small to perform detection, skip it.
					// Note the area is measured in half-pixels so the epsilon should never need to change.
					if (std::abs(tri_shard_sarea) < 1E-3)
						continue;

					float wa, wb, wc = 1.0f/3;

					// Get screen-space bounds of this triangle.
					geo::Rect2 sp_bounds(sp_a, sp_b);
					sp_bounds.include(sp_c);
					sp_bounds.round();
					sp_bounds.end = sp_bounds.end + geo::Vector2(1, 1); // Far boundaries are exclusive.
					sp_bounds = intersect(sp_bounds, screen_bounds);

					std::cout << "  Bounds: " << sp_bounds.start << ", " << sp_bounds.end << std::endl;

					// Iterate over bounding box.
					// Each iteration may produce a fragment.
					for (size_t x = sp_bounds.left(); x < sp_bounds.right(); x++) {
						for (size_t y = sp_bounds.top(); y < sp_bounds.bottom(); y++) {
							geo::Point2 samp(x, y);

							wc = cross(sp_b - sp_a, samp - sp_a) / tri_shard_sarea;
							wb = cross(samp - sp_a, sp_c - sp_a) / tri_shard_sarea;
							wa = 1 - wc - wb;

							if (debug)
								std::cout << "    Frag: " << samp << ", " << wa << ", " << wb << ", " << wc << std::endl;

							if (wa < 0 || wb < 0 || wc < 0)
								continue; // Fragment not inside the triangle.

							// Tie-beaking goes to the right triangle, failing that the lower triangle.
							// Prevent gaps and overlaps between faces sharing an edge.
							// With counter-clockwise winding, do not rasterize any pixel which lays on an edge traveling eastward or northward.
							// TODO: Pull out into a function and test this godforsaken gibberish.
							if (wa == 0) {
								float dx = sp_c.x - sp_b.x * (int) (tri_shard_sarea < 0);
								float dy = sp_c.y - sp_b.y * (int) (tri_shard_sarea < 0);
								if (!(dy > 0 || (dy == 0 && dx < 0))) continue;
							}

							if (wb == 0) {
								float dx = sp_a.x - sp_c.x * (int) (tri_shard_sarea < 0);
								float dy = sp_a.y - sp_c.y * (int) (tri_shard_sarea < 0);
								if (!(dy > 0 || (dy == 0 && dx < 0))) continue;
							}
							if (wc == 0) {
								float dx = sp_b.x - sp_a.x * (int) (tri_shard_sarea < 0);
								float dy = sp_b.y - sp_a.y * (int) (tri_shard_sarea < 0);
								if (!(dy > 0 || (dy == 0 && dx < 0))) continue;
							}

							//std::cout << "    INTERNAL: " << x << ", " << y << std::endl;

							float ndc_depth = proj_a.y * wa + proj_b.y * wb + proj_c.y * wc;

							// Depth check
							if (ndc_depth <= depth_buffer[y*width+x]) {
								//std::cout << "SKIPPING (" << ndc_depth << " >= " << depth_buffer[y*width+x] << ")" << std::endl;
								continue;
							}

							depth_buffer[y*width+x] = ndc_depth;

							// Equalize interpolation by dividing by depth.
							float fac_a = wa / proj_a.w;
							float fac_b = wb / proj_b.w;
							float fac_c = wc / proj_c.w;
							float depth_inv_lerp = fac_a + fac_b + fac_c;

							// Interpolate
							geo::Point3  new_xyz    = lerp(a.xyz,    b.xyz,    c.xyz,    fac_a, fac_b, fac_c) / depth_inv_lerp;
							geo::Point2  new_uv     = lerp(a.uv,     b.uv,     c.uv,     fac_a, fac_b, fac_c) / depth_inv_lerp;
							col::RGB     new_color  = lerp(a.color,  b.color,  c.color,  fac_a, fac_b, fac_c, depth_inv_lerp);

							// if (x == 1000 && y == 500) {
								// std::cout << "Verts: " << a.xyz << ", " << b.xyz << ", " << c.xyz << std::endl;
								// std::cout << "Transform: " << model_transform;
								// std::cout << "Global Verts: " << model_transform * a.xyz << ", " << model_transform * b.xyz << ", " << model_transform * c.xyz << std::endl;
							// }

							// Obtain fragment normal in global space.
							geo::Linear3 raw_TBN;
							switch (tri.norm_calc_method) {
								case top::Triangle::NormCalcMethod::SMOOTH:
								// TODO: Since it is normalized, can that division be removed?
								raw_TBN = geo::Linear3(
									lerp(a.normal, b.normal, c.normal, fac_a, fac_b, fac_c) / depth_inv_lerp,
									geo::Vector3::ZERO, // TODO: Add TBN to vertices.
									geo::Vector3::ZERO
								);
								raw_TBN.normalize();
								break;

								case top::Triangle::NormCalcMethod::FLAT:
								raw_TBN = tri.get_raw_TBN(model.mesh->vertices);
								break;

								default:
								assert(false);
							}

							// if (x == 1000 && y == 500) {
								// std::cout << "Local TBN: " << raw_TBN << ", " << "Global TBN: " << model_transform.basis() * raw_TBN << std::endl;
							// }

							fragment_buffer[y*width + x] = Fragment{
								&model, 0,
								model_transform * new_xyz,
								new_uv,
								model_transform.basis() * raw_TBN,
								new_color
							};
						}
					}

					std::cout << "Shard Completed." << std::endl;
				}

				std::cout << "Triangle Completed." << std::endl;
			}
		}

		std::cout << "Writing Colors" << std::endl;

		// Write colors
		for (size_t x = 0; x < width; x++) {
			for (size_t y = 0; y < height; y++) {
				const Fragment& fragment = fragment_buffer[y*width+x];
				result[x, y] = fragment.color;

				if (fragment.model_ptr != nullptr && fragment.material_id != wor::Model::NO_MATERIAL) {
					const mat::Material& material = *fragment.model_ptr->material_ptrs[fragment.material_id];

					// Attempt phong shading
					if (const mat::PhongMaterial* phong_material_ptr = dynamic_cast<const mat::PhongMaterial*>(&material)) {
						// Sample textures.
						col::RGB diffuse(phong_material_ptr->diffuse_col);
						if (phong_material_ptr->diffuse_ptr != nullptr) diffuse = phong_material_ptr->diffuse_ptr->sample(fragment.uv);

						col::RGB specular(phong_material_ptr->specular_col);
						if (phong_material_ptr->specular_ptr != nullptr) specular = phong_material_ptr->specular_ptr->sample(fragment.uv);

						col::RGB ambient(phong_material_ptr->ambient_col);
						if (phong_material_ptr->ambient_ptr != nullptr) ambient = phong_material_ptr->ambient_ptr->sample(fragment.uv);

						col::XYZ normal_col(0, 0, 255);
						if (phong_material_ptr->normal_ptr != nullptr) normal_col = phong_material_ptr->normal_ptr->sample(fragment.uv);

						// Luminance of the surface for each color channel, in nits (cd/m^2).
						float luminance[3] = {
							scene.ambient_luminance * ambient.r / 255.0f,
							scene.ambient_luminance * ambient.g / 255.0f,
							scene.ambient_luminance * ambient.b / 255.0f,
						};

						// Perform lambertian diffuse shading with phong specular reflections.
						for (size_t light_i = 0; light_i < flat_scene.lights.size(); light_i++) {
							const wor::Light& light = *flat_scene.lights[light_i];

							if (const wor::PointLight* point_light_ptr = dynamic_cast<const wor::PointLight*>(&light)) {
								const wor::PointLight& point_light = *point_light_ptr;

								geo::Vector3 L = point_light.transform.offset() - fragment.xyz;
								float light_sqr_distance = L.sqr_mag();
								
								if (light_sqr_distance > 0.0001) {
									L.normalize();
								}
								else {
									// Clamp light distance to avoid division by zero.
									light_sqr_distance = 0.0001;
									L = fragment.TBN.z().normalized();
								}

								// Calculate final world-space normal for lighting purposes.
								geo::Vector3 N;
								if (phong_material_ptr->normal_ptr != nullptr) {
									geo::Vector3 tangent_space_normal(
										normal_col.x /  128.0f - 1,
										normal_col.y / -128.0f + 1,
										normal_col.z /  128.0f - 1
									);
									tangent_space_normal.normalize();
									
									// if (x == 1000 && y == 500) {
										// std::cout << "TBN Basis:" << fragment.TBN;
										// std::cout << "Frag: " << fragment.TBN.z() << ", Map: " << fragment.TBN * tangent_space_normal << " From Tangent: " << normal << " From Color: " << normal_col << " At position: " << fragment.uv << std::endl;
									// }
									
									N = lerp(fragment.TBN.z(), fragment.TBN * tangent_space_normal, 0.8);
								}
								else {
									N = fragment.TBN.z();
								}
								
								const geo::Vector3 V = (camera.transform.offset() - fragment.xyz).normalized();

								float diffuse_luminance  = dot(L, N) * point_light.luminous_intensity / light_sqr_distance;

								// if (x == 1000 && y == 500) {
									// std::cout << "Light pos: " << point_light.transform.offset() << ", Frag pos: " << fragment.xyz << std::endl;
									// std::cout << "L: " << L << " . N: " << N << " = " << dot(L, N) << std::endl;
									// std::cout << "L . N: " << dot(L, N) << " . I: "<< point_light.luminous_intensity << " = " << diffuse_luminance << std::endl;
								// }

								if (diffuse_luminance > 0) {
									float specular_luminance = 0; // TODO implement

									luminance[0] += diffuse_luminance * diffuse.r + specular_luminance * specular.r;
									luminance[1] += diffuse_luminance * diffuse.g + specular_luminance * specular.g;
									luminance[2] += diffuse_luminance * diffuse.b + specular_luminance * specular.b;

									// if (x == 1000 && y == 500) {
										// std::cout << "Luminance: " << luminance[0] << ", " << luminance[1] << ", " << luminance[2] << std::endl;
									// }
								}
							}
							
							//std::cout << "Lighting Complete." << std::endl;
						}
						
						//std::cout << "Illumination Assignment." << std::endl;

						// Smooth-min the luminance and multiply by 255 to obtain the final color values.
						luminance[0] /= scene.max_luminance;
						luminance[1] /= scene.max_luminance;
						luminance[2] /= scene.max_luminance;

//						luminance[0] = luminance[0] - std::log(std::exp(scene.luminance_smooth_k * luminance[0]) + std::exp(scene.luminance_smooth_k)) / scene.luminance_smooth_k + 1;
//						luminance[1] = luminance[1] - std::log(std::exp(scene.luminance_smooth_k * luminance[1]) + std::exp(scene.luminance_smooth_k)) / scene.luminance_smooth_k + 1;
//						luminance[2] = luminance[2] - std::log(std::exp(scene.luminance_smooth_k * luminance[2]) + std::exp(scene.luminance_smooth_k)) / scene.luminance_smooth_k + 1;

						col::RGB final(
							(uint8_t) std::max(std::min(luminance[0] * 256, 255.0f), 0.0f),
							(uint8_t) std::max(std::min(luminance[1] * 256, 255.0f), 0.0f),
							(uint8_t) std::max(std::min(luminance[2] * 256, 255.0f), 0.0f)
						);

						result[x, y] = final;
						
						//std::cout << "Color written." << std::endl;
					}
				}
			} // end for loop
		}

		std::cout << "Render Complete." << std::endl;
	}
}
