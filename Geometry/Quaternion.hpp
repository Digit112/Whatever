#ifndef WE_GEO_QUATERNION
#define WE_GEO_QUATERNION

namespace we::geo {
	class Quaternion : public Point4 {
	public:
		Quaternion();
		Quaternion(float x, float y, float z, float w);
		
		/// Construct from axis and angle. Axis must be normalized!
		Quaternion(const Vector3& axis, float theta);
		
		/// Complex conjugate
		Quaternion operator~ () const &;
		Quaternion operator~ () &&;
		
		// Hamilton transform
		friend Quaternion operator* (const Quaternion& lhs, const Quaternion& rhs);
		friend Quaternion operator* (const Quaternion& lhs, Quaternion&& rhs);
		
		// Constants
		static const Quaternion INVALID;
		static const Quaternion IDENTITY;
		static const Quaternion ZERO;
	};
}

#endif
