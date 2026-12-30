#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"

namespace udalcova
{
  void scaleAll(Shape * const * const shapes, const std::size_t count, const point_t & point, const double k)
  {
    if (shapes == nullptr || count == 0)
    {
      throw std::invalid_argument("Empty array");
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Wrong scale");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShape(*shapes[i], point, k);
    }
  }

  void printAll(
    std::ostream & out, const Shape * const * const shapes, const char * const * const names, const std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      out << " " << names[i] << ": area = " << shapes[i]->getArea() << ", frame = ";
      printRect(out, shapes[i]->getFrameRect());
      out << "\n";
    }
    out << " Total area = " << sumArea(shapes, count) << "\n";
    out << " Total frame = ";
    printRect(out, totalFrame(shapes, count));
    out << "\n";
  }
}

int main()
{
  try
  {
    udalcova::Rectangle rect(4, 2, {1, 2});
    udalcova::Square square({-2, 3}, 3);
    constexpr udalcova::point_t bubblePos{1.0, 6.0};
    constexpr udalcova::point_t bubbleCenter{1.5, 6.5};
    constexpr double bubbleRadius = 2.0;
    udalcova::Bubble bubble(bubblePos, bubbleCenter, bubbleRadius);

    udalcova::Shape * const shapes[3] = {&rect, &square, &bubble};
    const char * const names[3] = {"R", "S", "B"};

    std::cout << "Before:\n";
    udalcova::printAll(std::cout, shapes, names, 3);
    std::cout << "Enter x, y and scale:\n";

    udalcova::point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      std::cerr << "Input error\n";
      return 1;
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      std::cerr << "Wrong scale\n";
      return 1;
    }

    udalcova::scaleAll(shapes, 3, point, k);
    std::cout << "After:\n";
    udalcova::printAll(std::cout, shapes, names, 3);
  }
  catch (const std::exception & err)
  {
    std::cerr << err.what() << "\n";
    return 1;
  }
  return 0;
}
