#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace stamboliyski
{
  class Rubber: public Shape
  {
  private:
    double inn_circ_rad_;
    double out_circ_rad_;
    double inn_circ_posx_;
    double inn_circ_posy_;
    double out_circ_posx_;
    double out_circ_posy_;
    static constexpr double pi_ = 3.1415;

  public:
    explicit Rubber(double in_c_rad, double out_c_rad, double in_c_px, double in_c_py, double out_c_px, double out_c_py);
    ~Rubber() override = default;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double x, double y, int mode) override;
    void scale(double scale) override;
  };
}

#endif
