#pragma once

#include <string>

#include "canvas/shape.hpp"

namespace canvas {

class Text final : public Shape {
private:
    std::string text_;

public:
    Text(Point pos, std::string text, std::uint64_t id = 0);

    const std::string& text() const noexcept { return text_; }

    void draw(Canvas& canvas) const override;
    std::unique_ptr<Shape> clone() const override;
    std::string toCommand() const override;
    std::string typeName() const override;
};

} // namespace canvas
