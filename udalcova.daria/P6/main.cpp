#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"

namespace udalcova
{
  void scaleAll(CompositeShape & shapes, const point_t & point, const double k)
  {
    if (shapes.empty())
    {
      throw std::logic_error("Empty composite shape");
    }
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Wrong scale");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleShape(shapes.get(i), point, k);
    }
  }

  void printAll(std::ostream & out, const CompositeShape & shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      out << " " << i + 1 << ": area = " << shapes.get(i).getArea() << ", frame = ";
      printRect(out, shapes.get(i).getFrameRect());
      out << "\n";
    }
    out << " Total area = " << shapes.getArea() << "\n";
    out << " Total frame = ";
    printRect(out, shapes.getFrameRect());
    out << "\n";
  }
}

int main()
{
  try
  {
    constexpr udalcova::point_t bubblePos{1.0, 6.0};
    constexpr udalcova::point_t bubbleCenter{1.5, 6.5};
    constexpr double bubbleRadius = 2.0;
    constexpr udalcova::point_t addedSquarePos{6.0, -1.0};

    udalcova::CompositeShape shapes;
    shapes.append(udalcova::Rectangle(4, 2, {1, 2}));
    shapes.append(udalcova::Square({-2, 3}, 3));
    shapes.preappend(udalcova::Bubble(bubblePos, bubbleCenter, bubbleRadius));
    shapes.add(1, udalcova::Square(addedSquarePos, 1));

    std::cout << "Before:\n";
    udalcova::printAll(std::cout, shapes);
    std::cout << "Enter x, y and scale:\n";

    udalcova::point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      std::cerr << "Input error\n";
      return 1;
    }

    udalcova::CompositeShape copy(shapes);
    udalcova::scaleAll(shapes, point, k);
    std::cout << "After:\n";
    udalcova::printAll(std::cout, shapes);

    copy.dropFirst();
    copy.remove(1);
    copy.dropLast();
    std::cout << "Sizes: " << shapes.size() << " and " << copy.size() << " (copy is independent)\n";

    udalcova::CompositeShape moved(std::move(copy));
    std::cout << "After move: " << moved.size() << " and " << copy.size() << "\n";
    std::cout << "First area = " << moved.first().getArea() << ", last area = " << moved.last().getArea() << "\n";
  }
  catch (const std::exception & err)
  {
    std::cerr << err.what() << "\n";
    return 1;
  }
  return 0;
}
