#ifndef WE_WOR_OBJECT
#define WE_WOR_OBJECT

namespace we::wor {
	/// Polymorphic base class of all entities with transforms.
	class Object {
	public:
		geo::Affine3 transform;
		
		Object();
		Object(const geo::Affine3& transform);
		
		/// Translate this object by the specified offset.
		void translate(geo::Vector3);
		
		/// Scale the basis of this object's transform.
		/// Does not move the object origin.
		void scale(geo::Vector3);
		
		/// Rotate the basis of this object's transform.
		/// Does not move the object origin.
		void rotate(geo::Quaternion);
		
		/// Returns "Object"
		virtual std::string get_type_str() const;
		
		// Virtual destructor.
		virtual ~Object() = default;
	};
}

#include "Object.cpp"

#endif