#pragma once

#include "canvas/shape.hpp"

// Daire şekli. Shape sınıfından türetilmiştir.
namespace canvas {

class Circle final : public Shape {
private:
    int radius_;

public:
    Circle(Point center, int radius, char brush, std::uint64_t id = 0);

    int radius() const noexcept { return radius_; }

    void draw(Canvas& canvas) const override;
    std::unique_ptr<Shape> clone() const override;
    std::string toCommand() const override;
    std::string typeName() const override;
};

} // namespace canvas
