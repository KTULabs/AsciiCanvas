#pragma once

#include "canvas/shape.hpp"

namespace canvas {

class Line final : public Shape {
private:
    Point end_;

public:
    Line(Point start, Point end, char brush, std::uint64_t id = 0);

    Point end() const noexcept { return end_; }

    // Çizgi taşınırken başlangıç noktasıyla beraber bitiş noktasını da kaydırmamız gerekiyor.
    void move(Point delta) noexcept override;

    void draw(Canvas& canvas) const override;
    std::unique_ptr<Shape> clone() const override;
    std::string toCommand() const override;
    std::string typeName() const override;
};

} // namespace canvas
