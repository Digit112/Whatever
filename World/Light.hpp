#ifndef WE_WOR_LIGHT
#define WE_WOR_LIGHT

namespace we::wor {
	class Light : public Object {
	public:
		float brightness;
	};
}

#include "Light.cpp"

#endif