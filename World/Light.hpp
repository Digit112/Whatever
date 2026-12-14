#ifndef WE_WOR_LIGHT
#define WE_WOR_LIGHT

namespace we::wor {
	/// Polymorphic base class in
	class Light : public Node {
	protected:
		Light(geo::Affine3 affine, float luminous_intensity, col::RGB color);

	public:
		/// Luminous intensity of the light source, measured in Candelas (cd).
		float luminous_intensity;

		/// Color of the light. Each channel acts to multiply the power of the light.
		col::RGB color;

		Light() = delete;

		/// Returns "Light"
		virtual std::string get_type_str() const;
	};
}

#include "Light.cpp"

#endif
