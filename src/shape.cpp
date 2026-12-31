#include "canvas/shape.hpp"

namespace canvas {

Shape::Shape(Point pos, char brush, std::uint64_t id) noexcept
    : id_(id), pos_(pos), brush_(brush) {}

void Shape::move(Point delta) noexcept {
    pos_ += delta;
}

} // namespace canvas
