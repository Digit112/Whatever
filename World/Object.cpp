
namespace we::wor {
	Object::Object() : transform(geo::Affine3::IDENTITY) {}
	
	Object::Object(const geo::Affine3& transform) : transform(transform) {}
	
	void Object::translate(geo::Vector3 tra)
	{ transform.translate(tra); }
	
	void Object::scale(geo::Vector3 sca) {
		transform.basis().scale(sca);
	}
	
	void Object::rotate(geo::Quaternion rot) {
		transform.basis().rotate(rot);
	}
	
	std::string Object::get_type_str() const {
		return "Object";
	}
}