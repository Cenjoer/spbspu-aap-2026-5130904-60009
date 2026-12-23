#ifndef RING_HPP
#define RING_HPP
#include "shape.hpp"

class Ring : public Shape
{
public:
  Ring(point_t pos, double outerRadius, double innerRadius);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  double outerRadius_;
  double innerRadius_;
  point_t pos_;
};

#endif
