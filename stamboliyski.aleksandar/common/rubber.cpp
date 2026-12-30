#include <cmath>
#include <stdexcept>
#include "rubber.hpp"

stamboliyski::Rubber::Rubber(double in_c_rad, double out_c_rad, double in_c_px, double in_c_py, double out_c_px, double out_c_py)
{
  if (in_c_rad <= 0 || out_c_rad <= 0)
  {
    throw std::invalid_argument("Invalid radius value");
  }
  const double in_out_posx_diff = out_c_px - in_c_px;
  const double in_out_posy_diff = out_c_py - in_c_py;
  const double vector_lenght = std::sqrt(in_out_posx_diff * in_out_posx_diff + in_out_posy_diff * in_out_posy_diff);
  if (in_c_rad + vector_lenght >= out_c_rad)
  {
    throw std::invalid_argument("Inner circle exceeds the confines of the outer one");
  }
  inn_circ_rad_ = in_c_rad;
  out_circ_rad_ = out_c_rad;
  inn_circ_posx_ = in_c_px;
  inn_circ_posy_ = in_c_py;
  out_circ_posx_ = out_c_px;
  out_circ_posy_ = out_c_py;
}
double stamboliyski::Rubber::getArea() const
{
  return pi_ * out_circ_rad_ * out_circ_rad_ - pi_ * inn_circ_rad_ * inn_circ_rad_;
}
stamboliyski::rectangle_t stamboliyski::Rubber::getFrameRect() const
{
  const double rec_side = out_circ_rad_ * 2;
  rectangle_t rect = {rec_side, rec_side, {out_circ_posx_, out_circ_posy_}};
  return rect;
}
void stamboliyski::Rubber::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    const double in_out_posx_difference = out_circ_posx_ - inn_circ_posx_;
    const double in_out_posy_difference = out_circ_posy_ - inn_circ_posy_;
    inn_circ_posx_ = x;
    inn_circ_posy_ = y;
    out_circ_posx_ = in_out_posx_difference + inn_circ_posx_;
    out_circ_posy_ = in_out_posy_difference + inn_circ_posy_;
  }
  else
  {
    inn_circ_posx_ += x;
    inn_circ_posy_ += y;
    out_circ_posx_ += x;
    out_circ_posy_ += y;
  }
}
void stamboliyski::Rubber::scale(double scale)
{
  double in_out_posx_difference = out_circ_posx_ - inn_circ_posx_;
  double in_out_posy_difference = out_circ_posy_ - inn_circ_posy_;
  in_out_posx_difference *= scale;
  in_out_posy_difference *= scale;
  out_circ_posx_ = in_out_posx_difference + inn_circ_posx_;
  out_circ_posy_ = in_out_posy_difference + inn_circ_posy_;
  inn_circ_rad_ *= scale;
  out_circ_rad_ *= scale;
}
