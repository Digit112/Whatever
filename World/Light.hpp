#ifndef WE_WOR_LIGHT
#define WE_WOR_LIGHT

namespace we::wor {
	class Light : public Node {
	public:
		float brightness;
		
		/// Returns "Light"
		virtual std::string get_type_str() const;
	};
}

#include "Light.cpp"

#endif