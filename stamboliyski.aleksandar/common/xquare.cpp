#include "xquare.hpp"
#include <cmath>

Xquare::Xquare(double side, double pos_x, double pos_y)
{
  side_ = side;
  pos_x_ = pos_x;
  pos_y_ = pos_y;
}
double Xquare::getArea() const
{
  return side_ * side_;
}
rectangle_t Xquare::getFrameRect() const
{
  const double rec_side = side_ * std::sqrt(2);
  rectangle_t rect = {rec_side, rec_side, {pos_x_, pos_y_}};
  return rect;
}
void Xquare::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    pos_x_ = x;
    pos_y_ = y;
  }
  else
  {
    pos_x_ += x;
    pos_y_ += y;
  }
}
void Xquare::scale(double scale)
{
  side_ *= scale;
}
