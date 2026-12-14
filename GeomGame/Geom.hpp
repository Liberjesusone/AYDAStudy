/**
 * @file Geom.hpp
 * @author AUTHOR
 */

#include "Definitions.hpp"
#include "point2D.hpp"
#include "segment.hpp"
#include "vector2D.hpp"
#include <stdexcept>
const double EP = std::numeric_limits<double>::epsilon();
using ull = unsigned long long;

inline double det(const Point2D& a, const Point2D& b, const Point2D& c) noexcept
{
  auto deter = (b.get_x() - a.get_x()) * (c.get_y() - a.get_y()) - (b.get_y() - a.get_y()) * (c.get_x() - a.get_x());
  return abs(deter) <= EP ? 0 : deter;
}
inline bool in_segment(const Point2D& a, const Point2D& b, const Point2D& c) noexcept
{
  return (c.get_x() >= min(a.get_x(), b.get_x())) && (c.get_x() <= max(a.get_x(), b.get_x())) &&
         (c.get_y() >= min(a.get_y(), b.get_y())) && (c.get_y() <= max(a.get_y(), b.get_y()));
}
inline bool inter(const GenSegment<Point2D>& seg_a, const GenSegment<Point2D>& seg_b) noexcept
{
  Point2D a = seg_a.get_src_point();
  Point2D b = seg_a.get_tgt_point();
  Point2D c = seg_b.get_src_point();
  Point2D d = seg_b.get_tgt_point();
  double deter1 = det(a, b, c);
  double deter2 = det(a, b, d);
  double deter3 = det(c, d, a);
  double deter4 = det(c, d, b);

  // if any dot is collineal with a line and is in its range that means it's inside the line
  if ( (deter1 == 0 && in_segment(a,b,c)) || 
       (deter2 == 0 && in_segment(a,b,d)) || 
       (deter3 == 0 && in_segment(c,d,a)) || 
       (deter4 == 0 && in_segment(c,d,b)) )
    return true;

  // else c and d must be in different sides from ab-> and viceversa
  if ((deter1 < 0 != deter2 < 0) &&
      (deter3 < 0 != deter4 < 0))
      return true;
    
  return false;
}

// Checks whether p is inside of the obstacle o.
inline bool is_inside(const Point2D& p, const Obstacle& o)
{ 
  bool is_edge_or_vertex = false;
  ull intersects_times = 0;
  o.exists_it(o.segments_begin(), o.segments_end(),  // A const copy of the R-value
              [&intersects_times, &p, &is_edge_or_vertex](const GenSegment<Point2D>& seg) -> bool
  {
    Point2D a = seg.get_src_point();
    Point2D b = seg.get_tgt_point();

    // if it's a vertex
    if (a == p || b == p) is_edge_or_vertex = true;

    double deter = det(a, b, p);
    // if it's collineal and is in segment means belongs to an edge
    if (deter == 0 && in_segment(a, b, p)) is_edge_or_vertex = true;
    
    // if p is in y range, and its x is less than the intersection x
    if (((a.get_y() > p.get_y()) != (b.get_y() > p.get_y())) &&
        p.get_x() <= a.get_x() + (p.get_y() - a.get_y())*(b.get_x() - a.get_x())/(b.get_y() - a.get_y()) )
      ++intersects_times;

    return is_edge_or_vertex; // if false continues the foreach else stops 
  });
 
  return is_edge_or_vertex || (intersects_times % 2 != 0);
}

// Checks whether p is inside of any of the obstacles in os.
inline bool is_inside(const Point2D& p, const std::list<Obstacle>& os)
{
  for (const auto& o : os)
    if (is_inside(p, o))
      return true;

  return false;
}

// Checks whether s intersects with the obstacle o.
inline bool intersects(const Segment& s, const Obstacle& o)
{
  return o.exists_it(o.segments_begin(), o.segments_end(), 
              [&s](GenSegment<Point2D> o_seg) -> bool // Copy of the R-value
  {
    return inter(s, o_seg);
  });
}

// Checks whether s intersects with any of the obstacles in os.
inline bool intersects(const Segment& s, const std::list<Obstacle>& os)
{
  for (const auto& o : os)
    if (intersects(s, o))
      return true;

  return false;
}

// Translate the vector, dx units horizontally and dy units vertically.
inline Vector2D translate(const Vector2D& v, double dx, double dy)
{
  auto aux = Vector2D(v);
  aux.add_scaled_vector(Vector2D(dx, dy), 1);
  return aux; 
}

// Rotates the vector a degrees respect the origin (0.f, 0.f)
inline Vector2D rotate(const Vector2D& v, double a)
{
  double angle = degree_to_radian(a) - v.angle_with(Vector2D(1, 0)); 
  double magnitude = v.magnitude();
  return Vector2D(cos(angle) * magnitude, sin(angle) * magnitude);
}

// Rotates the vector a degrees respect u.
inline Vector2D rotate_around(const Vector2D& v, double a, const Vector2D& u)
{
  auto aux = v - u; // we rest the origin to alling 
  aux = rotate(aux, a);    // then when u is the origin we rotate v a degrees 
  return aux + u;             // we get v back to its position 
}

inline VisionArea build_vision_area(const Vector2D& p, const Vector2D& f, double r, double a)
{
  return VisionArea(p, p + rotate(f, -a) * r, p + rotate(f, a) * r, r);
}

// Checks whether p is inside of va.
inline bool is_inside(const Point2D& p, const VisionArea& va)
{
  Vector2D p_vec = Vector2D(p.get_x(), p.get_y());
  Vector2D cam_point = get<0>(va);
  Vector2D from_va_to_p = p_vec - cam_point;
  double radius = get<3>(va);

  // is inside of the circle
  if (from_va_to_p.magnitude() >= radius) return false;

  // is p to right of left line and to left of right line 
  Vector2D right_line = get<1>(va) - cam_point;
  Vector2D left_line = get<2>(va) - cam_point;
  if (right_line.is_to_right_on_from(p_vec - cam_point) && 
      left_line.is_to_left_on_from(p_vec - cam_point))
    return true;

  return false;
}

// --- Convex Hull Implementations ---

// Returns 1 if counter-clockwise, -1 if clockwise, 0 if collinear
inline int orientation(const Point2D& p, const Point2D& q, const Point2D& r)
{
  throw std::logic_error("To implement");
}

inline double dist_sq(const Point2D& p1, const Point2D& p2)
{
  throw std::logic_error("To implement");
}

inline std::vector<Point2D> convex_hull_graham(std::vector<Point2D> points)
{
  throw std::logic_error("To implement");
}

inline std::vector<Point2D> convex_hull_jarvis(const std::vector<Point2D>& points)
{
  throw std::logic_error("To implement");
}
