#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/ring.hpp"

#include <iostream>
#include <stdexcept>
#include <cmath>

namespace
{
  const char* INVALID_INPUT = "Invalid input";
  const char* INVALID_SCALE_FACTOR = "Invalid scale factor";
}

namespace zybtsev
{
  void printShape(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame rectangle: "
              << frame.width << " x " << frame.height << '\n';
    std::cout << "Center: ("
              << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void scaleShapes(Shape** shapes, std::size_t count, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      shapes[i]->scale(factor);
    }
  }
}

int main()
{
  try
  {
    zybtsev::Rectangle rectangle1({0.0, 0.0}, 4.0, 3.0);
    zybtsev::Rectangle rectangle2({5.0, 2.0}, 2.0, 6.0);

    zybtsev::Ring ring1({-2.0, 1.0}, 4.0, 2.0);
    zybtsev::Ring ring2({3.0, -1.0}, 3.0, 1.0);

    zybtsev::Ellipse ellipse1({2.0, 2.0}, 3.0, 2.0);
    zybtsev::Ellipse ellipse2({-3.0, 4.0}, 2.0, 1.5);

    zybtsev::Shape* shapes[] = {
      &rectangle1,
      &rectangle2,
      &ring1,
      &ring2,
      &ellipse1,
      &ellipse2
    };

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Initial shapes:\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + 1 << ":\n";
      zybtsev::printShape(*shapes[i]);
    }

    double factor = 0.0;

    std::cout << "\nEnter scale factor: ";

    if (!(std::cin >> factor))
    {
      throw std::invalid_argument(INVALID_INPUT);
    }

    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument(INVALID_SCALE_FACTOR);
    }

    zybtsev::scaleShapes(shapes, count, factor);

    std::cout << "\nScaled shapes:\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "\nShape " << i + 1 << ":\n";
      zybtsev::printShape(*shapes[i]);
    }
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
