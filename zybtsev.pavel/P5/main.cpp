#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <stdexcept>

void scaleShapes(Shape** shapes, int count,
                 point_t point, double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 ||
      !std::isfinite(point.x) || !std::isfinite(point.y))
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }

  for (int i = 0; i < count; ++i)
  {
    rectangle_t frame = shapes[i]->getFrameRect();

    point_t oldPos = frame.pos;

    point_t newPos = {
      point.x + factor * (oldPos.x - point.x),
      point.y + factor * (oldPos.y - point.y)
    };

    if (!std::isfinite(newPos.x) ||
        !std::isfinite(newPos.y))
    {
      throw std::invalid_argument("Invalid resulting position");
    }

    shapes[i]->scale(factor);

    shapes[i]->move(
      newPos.x - oldPos.x,
      newPos.y - oldPos.y
    );
  }
}

void printShapes(Shape** shapes, int count)
{
  double totalArea = 0.0;

  double minX = 0.0;
  double maxX = 0.0;
  double minY = 0.0;
  double maxY = 0.0;

  for (int i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();

    rectangle_t frame = shapes[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    totalArea += area;

    if (i == 0)
    {
      minX = left;
      maxX = right;
      minY = bottom;
      maxY = top;
    }
    else
    {
      minX = std::min(minX, left);
      maxX = std::max(maxX, right);

      minY = std::min(minY, bottom);
      maxY = std::max(maxY, top);
    }

    std::cout << "Figure " << i + 1 << ":\n";

    std::cout << "Area: " << area << '\n';

    std::cout << "Frame rectangle:\n";
    std::cout << "Width: " << frame.width << '\n';
    std::cout << "Height: " << frame.height << '\n';

    std::cout << "Center: ("
              << frame.pos.x << ", "
              << frame.pos.y << ")\n\n";
  }

  std::cout << "Total area: " << totalArea << '\n';

  std::cout << "Overall frame rectangle:\n";

  std::cout << "Width: " << maxX - minX << '\n';

  std::cout << "Height: " << maxY - minY << '\n';

  std::cout << "Center: ("
            << (minX + maxX) / 2.0 << ", "
            << (minY + maxY) / 2.0 << ")\n";
}

int main()
{
  try
  {
    Rectangle rectangle(
      {2.0, 3.0}, 4.0, 6.0
    );

    Rectangle rectangle2(
      {-3.0, 2.0}, 2.0, 3.0
    );

    Ring ring(
      {5.0, 4.0}, 3.0, 1.5
    );

    Ring ring2(
      {-5.0, -2.0}, 2.0, 0.5
    );

    Ellipse ellipse(
      {0.0, -4.0}, 4.0, 2.0
    );

    Ellipse ellipse2(
      {7.0, -3.0}, 2.0, 5.0
    );

    Shape* shapes[] = {
      &rectangle,
      &rectangle2,
      &ring,
      &ring2,
      &ellipse,
      &ellipse2
    };

    const int count = sizeof(shapes) / sizeof(shapes[0]);
    std::cout << "BEFORE SCALING\n\n";
    printShapes(shapes, count);
    point_t scalingPoint;
    double factor;
    std::cout << "\nEnter scaling point (x y): ";
    if (!(std::cin >> scalingPoint.x >> scalingPoint.y))
    {
      throw std::invalid_argument("Invalid scaling point");
    }
    std::cout << "Enter scaling factor: ";
    if (!(std::cin >> factor))
    {
      throw std::invalid_argument("Invalid scaling factor");
    }
    if (!std::isfinite(scalingPoint.x) || !std::isfinite(scalingPoint.y) || !std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }
    scaleShapes(shapes, count, scalingPoint, factor);
    std::cout << "\nAFTER SCALING\n\n";
    printShapes(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}

