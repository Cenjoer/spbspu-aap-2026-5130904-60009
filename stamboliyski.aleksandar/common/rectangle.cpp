#include "rectangle.hpp"
#include <iostream>

Rectangle::Rectangle(double width, double height, double pos_x, double pos_y)
{
  rectangle_.width = width;
  rectangle_.height = height;
  rectangle_.pos.x = pos_x;
  rectangle_.pos.y = pos_y;
}
double Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}
rectangle_t Rectangle::getFrameRect() const
{
  return rectangle_;
}
void Rectangle::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    rectangle_.pos.x = x;
    rectangle_.pos.y = y;
  }
  else
  {
    rectangle_.pos.x += x;
    rectangle_.pos.y += y;
  }
}
void Rectangle::scale(double scale)
{
  if (scale > 0)
  {
    rectangle_.width *= scale;
    rectangle_.height *= scale;
  }
  else
  {
    throw std::logic_error("scale <= 0");
  }
}
