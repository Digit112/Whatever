
namespace we::geo {
	Quaternion::Quaternion() : Quaternion(Quaternion::INVALID) {}
	Quaternion::Quaternion(float x, float y, float z, float w) : Point4(x, y, z, w) {}
	
	Quaternion::Quaternion(const Vector3& axis, float theta)
		: Point4(axis.x*sin(theta/2), axis.y*sin(theta/2), axis.z*sin(theta/2), cos(theta/2)) {}
	
	Quaternion Quaternion::operator~ () const &
	{ return Quaternion(-this->x, -this->y, -this->z, this->w); }
	
	Quaternion Quaternion::operator~ () &&
	{ this->x = -this->x; this->y = -this->y; this->z = -this->z; return *this; }
	
	/// Hamilton transform
	Quaternion operator* (const Quaternion& lhs, const Quaternion& rhs)
	{ return lhs * std::move(Quaternion(rhs)); }
	
	/// Hamilton transform
	Quaternion operator* (const Quaternion& lhs, Quaternion&& rhs) {
		float rhs_w = lhs.w*rhs.w - lhs.x*rhs.x - lhs.y*rhs.y - lhs.z*rhs.z;
		float rhs_x = lhs.w*rhs.x + lhs.x*rhs.w + lhs.y*rhs.z - lhs.z*rhs.y;
		float rhs_y = lhs.w*rhs.y - lhs.x*rhs.z + lhs.y*rhs.w + lhs.z*rhs.x;
		rhs.z       = lhs.w*rhs.z + lhs.x*rhs.y - lhs.y*rhs.x + lhs.z*rhs.w;
		
		rhs.w = rhs_w;
		rhs.x = rhs_x;
		rhs.y = rhs_y;
		
		return rhs;
	}
	
	// ---- Consts ---- //
	const Quaternion Quaternion::INVALID{NAN, NAN, NAN, NAN};
	const Quaternion Quaternion::IDENTITY{0, 0, 0, 1};
	const Quaternion Quaternion::ZERO{0, 0, 0, 0};
}
