
namespace we::geo {
	Complex::Complex() : Complex(Complex::INVALID) {}
	Complex::Complex(float x, float y) : Point2(x, y) {}
	
	Complex Complex::operator~ () const &
	{ return Complex(this->x, -this->y); }
	
	Complex Complex::operator~ () &&
	{ this->y = -this->y; return *this; }
	
	Complex operator* (const Complex& lhs, const Complex& rhs)
	{ return lhs * std::move(Complex(rhs)); }
	
	Complex operator* (const Complex& lhs, Complex&& rhs) {
		float rhs_x = lhs.x*rhs.x - lhs.y*rhs.y;
		rhs.y = lhs.x*rhs.y + lhs.y*rhs.x;
		rhs.x = rhs_x;
		return rhs;
	}
	
	// ---- Consts ---- //
	const Complex Complex::INVALID{NAN, NAN};
	const Complex Complex::IDENTITY{1, 0};
	const Complex Complex::ZERO{0, 0};
}