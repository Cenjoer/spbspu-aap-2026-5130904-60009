#include "ring.hpp"
#include <cmath>
#include <stdexcept>

Ring::Ring(point_t pos, double outerRadius, double innerRadius)
    : outerRadius_(outerRadius), innerRadius_(innerRadius), pos_(pos) {
  if (!std::isfinite(outerRadius_) || !std::isfinite(innerRadius_) ||
      outerRadius_ <= 0.0 || innerRadius_ <= 0.0 ||
      innerRadius_ >= outerRadius_ || !std::isfinite(pos_.x) ||
      !std::isfinite(pos_.y)) {
    throw std::invalid_argument("Invalid ring parameters");
  }
}

double Ring::getArea() const {
  const double pi = std::acos(-1.0);
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

rectangle_t Ring::getFrameRect() const {
  const double diameter = 2.0 * outerRadius_;
  return {diameter, diameter, pos_};
}

void Ring::move(point_t pos) { pos_ = pos; }

void Ring::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void Ring::scale(double factor) {
  if (!std::isfinite(factor) || factor <= 0.0 ||
      !std::isfinite(outerRadius_ * factor) ||
      !std::isfinite(innerRadius_ * factor)) {
    throw std::invalid_argument("Invalid scale factor");
  }

  outerRadius_ *= factor;
  innerRadius_ *= factor;
}
