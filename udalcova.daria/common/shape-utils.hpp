#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "base-types.hpp"
#include "shape.hpp"
#include <cstddef>
#include <iosfwd>

namespace udalcova {
double sumArea(const Shape *const *shapes, std::size_t count);
rectangle_t totalFrame(const Shape *const *shapes, std::size_t count);
void scaleShape(Shape &shape, const point_t &point, double k);
void printRect(std::ostream &out, const rectangle_t &rect);
} // namespace udalcova

#endif
