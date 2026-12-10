
namespace we::geo {
	Rect2::Rect2(Point2 new_start, Point2 new_end)
		: start(new_start), end(new_end)
	{
		if (start.x > end.x) std::swap(start.x, end.x);
		if (start.y > end.y) std::swap(start.y, end.y);
	}
	
	Rect2::Rect2(Point2 start, Vector2 size) :Rect2(start, start+size) {}
	
	float Rect2::width() const
	{ return end.x - start.x; }
	
	float Rect2::height() const
	{ return end.y - start.y; }
	
	Vector2 Rect2::size() const
	{ return end - start; }
	
	Point2 Rect2::center() const
	{ return start + size() / 2; }
	
	float Rect2::area() const
	{ return width() * height(); }
	
	float Rect2::perimeter() const
	{ return width() * 2 + height() * 2; }
	
	float Rect2::left()   const { return start.x; }
	float Rect2::right()  const { return end.x;   }
	float Rect2::top()    const { return start.y; }
	float Rect2::bottom() const { return end.y;   }
	
	void Rect2::floor()
	{ start.floor(); end.floor(); }
	
	void Rect2::ceil()
	{ start.ceil(); end.ceil(); }
	
	void Rect2::round()
	{ start.round(); end.round(); }
	
	void Rect2::zoom(float factor) {
		assert(factor > 0);
		
		Vector2 new_size = size() / factor;
		
		start = center() - new_size / 2;
		end = start + new_size;
	}
	
	void Rect2::include(const Point2& point) {
		if (point.x < left())
			start.x = point.x;
		else if (point.x > right())
			end.x = point.x;
		
		if (point.y < top())
			start.y = point.y;
		else if (point.y > bottom())
			end.y = point.y;
	}
	
	Rect2 intersect(const Rect2& lhs, const Rect2& rhs) {
		if (lhs.left() > rhs.right() || rhs.left() > lhs.right() || lhs.top() > rhs.bottom() || rhs.top() > lhs.bottom())
			return Rect2::INVALID;
		
		return Rect2(
			Point2(
				std::max(lhs.left(), rhs.left()),
				std::max(lhs.top(), rhs.top())
			),
			Point2(
				std::min(lhs.right(), rhs.right()),
				std::min(lhs.bottom(), rhs.bottom())
			)
		);
	}
	
	const Rect2 Rect2::INVALID{Point2::INVALID, Point2::INVALID};
}