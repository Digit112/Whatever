#ifndef WE_GEO_COMPLEX
#define WE_GEO_COMPLEX

namespace we::geo {
	class Complex : public Point2 {
	public:
		Complex();
		Complex(float x, float y);
		
		/// Complex conjugate
		Complex operator~ () const &;
		/// Complex conjugate
		Complex operator~ () &&;
	
		friend Complex operator* (const Complex& lhs, const Complex& rhs);
		friend Complex operator* (const Complex& lhs, Complex&& rhs);
		
		// Constants
		static const Complex INVALID;
		static const Complex IDENTITY;
		static const Complex ZERO;
	};
}

#endif