#ifndef WE_GEO_RECT2
#define WE_GEO_RECT2

namespace we::geo {
	/// Unsigned, axis-aligned rectangular area.
	/// Always guarantees start.x < end.x and start.y < end.y
	class Rect2 {
	public:
		Point2 start = Point2::INVALID;
		Point2 end = Point2::INVALID;
		
		/// Construct from start and end points.
		/// Values are swapped as needed to ensure start < end.
		Rect2(Point2 start, Point2 end);
		
		/// Construct from start point and size.
		/// Values are swapped as needed to ensure start < end.
		Rect2(Point2 start, Vector2 size);
		
		float width() const;
		float height() const;
		
		/// Returns a vector containing width and height.
		Vector2 size() const;
		
		Point2 center() const;
		float area() const;
		float perimeter() const;
		
		/// The minimum X value.
		float left() const;
		
		/// The maximum X value.
		float right() const;
		
		/// The minimum Y value.
		float top() const;
		
		/// The maximum Y value.
		float bottom() const;
		
		/// Floors the start and end points.
		void floor();
		
		/// Ceils the start and end points.
		void ceil();
		
		/// Rounds the start and end points.
		void round();
		
		/// Scales around the center of the rectangle by the reciprocal of the passed factor.
		/// Asserts factor > 0.
		void zoom(float factor);
		
		/// Expand the rect to include the given point.
		void include(const Point2& point);
		
		/// Obtain the overlapping area between two rectangles.
		friend Rect2 intersect(const Rect2& lhs, const Rect2& rhs);
		
		static const Rect2 INVALID;
	};
}

#endif