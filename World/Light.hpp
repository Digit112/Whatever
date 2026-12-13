#ifndef WE_WOR_LIGHT
#define WE_WOR_LIGHT

namespace we::wor {
	/// Polymorphic base class in
	class Light : public Node {
	public:
		/// Watts of energy emitted in the form of light.
		float power;

		/// Color of the light. Each channel acts to multiply the power of the light.
		col::RGB color;

		Light() = delete;

		/// Returns "Light"
		virtual std::string get_type_str() const;
	};
}

#include "Light.cpp"

#endif
