#pragma once

#include "canvas/shape.hpp"

// Dikdörtgen şekli. Shape sınıfından türetilmiştir.
namespace canvas {

class Rectangle final : public Shape {
private:
    int width_;
    int height_;
    bool filled_;

public:
    Rectangle(Point pos, int width, int height, char brush, bool filled = true, std::uint64_t id = 0);

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    bool isFilled() const noexcept { return filled_; }

    void draw(Canvas& canvas) const override; // Override: Taban sınıfın sanal işlevini geçersiz kılar.
    std::unique_ptr<Shape> clone() const override;
    std::string toCommand() const override;
    std::string typeName() const override;
};

} // namespace canvas
