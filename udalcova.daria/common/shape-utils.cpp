#include "shape-utils.hpp"

#include <ostream>
#include <stdexcept>

double udalcova::sumArea(const Shape *const *const shapes,
                         const std::size_t count) {
  double total = 0;
  for (std::size_t i = 0; i < count; ++i) {
    total += shapes[i]->getArea();
  }
  return total;
}

udalcova::rectangle_t udalcova::totalFrame(const Shape *const *const shapes,
                                           const std::size_t count) {
  if (shapes == nullptr || count == 0) {
    throw std::invalid_argument("Empty array");
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / 2;
  double max_x = first.pos.x + first.width / 2;
  double min_y = first.pos.y - first.height / 2;
  double max_y = first.pos.y + first.height / 2;
  for (std::size_t i = 1; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    if (frame.pos.x - frame.width / 2 < min_x) {
      min_x = frame.pos.x - frame.width / 2;
    }
    if (frame.pos.x + frame.width / 2 > max_x) {
      max_x = frame.pos.x + frame.width / 2;
    }
    if (frame.pos.y - frame.height / 2 < min_y) {
      min_y = frame.pos.y - frame.height / 2;
    }
    if (frame.pos.y + frame.height / 2 > max_y) {
      max_y = frame.pos.y + frame.height / 2;
    }
  }
  return rectangle_t{max_x - min_x, max_y - min_y,
                     point_t{(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void udalcova::scaleShape(Shape &shape, const point_t &point, const double k) {
  const point_t before = shape.getFrameRect().pos;
  shape.move(point_t{0, 0});
  const point_t moved = shape.getFrameRect().pos;
  const double dx = before.x - moved.x;
  const double dy = before.y - moved.y;
  shape.scale(k);
  shape.move(dx * k + point.x * (1 - k), dy * k + point.y * (1 - k));
}

void udalcova::printRect(std::ostream &out, const rectangle_t &rect) {
  out << "(" << rect.width << ", " << rect.height << ", [" << rect.pos.x << ", "
      << rect.pos.y << "])";
}
