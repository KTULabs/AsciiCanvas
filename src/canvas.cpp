#include "canvas/canvas.hpp"
#include "canvas/exceptions.hpp"

#include <cstddef>
#include <ostream>

namespace canvas {

Canvas::Canvas(int width, int height, char background)
    : width_(width), height_(height), background_(background) {
    if (width <= 0 || height <= 0) {
        throw CommandError("tuval", "Tuval genisligi ve yuksekligi pozitif olmalidir.");
    }
    const std::size_t total = static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
    buffer_ = std::make_unique<char[]>(total);
    clear();
}

void Canvas::clear() {
    clear(background_);
}

void Canvas::clear(char fill) {
    const std::size_t total = static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
    for (std::size_t i = 0; i < total; ++i) {
        buffer_[i] = fill;
    }
}

bool Canvas::inBounds(Point p) const noexcept {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}

void Canvas::put(Point p, char ch) noexcept {
    // Tuval dışına taşan noktaları sessizce kırpıyoruz, hata vermesin.
    if (!inBounds(p)) {
        return;
    }
    const std::size_t index = static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width_) +
                              static_cast<std::size_t>(p.x);
    buffer_[index] = ch;
}

char Canvas::get(Point p) const noexcept {
    if (!inBounds(p)) {
        return '\0';
    }
    const std::size_t index = static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width_) +
                              static_cast<std::size_t>(p.x);
    return buffer_[index];
}

void Canvas::print(std::ostream& os) const {
    auto printBorder = [&]() {
        os << '+';
        for (int x = 0; x < width_; ++x) {
            os << '-';
        }
        os << "+\n";
    };

    printBorder();
    for (int y = 0; y < height_; ++y) {
        const char* row = buffer_.get() + static_cast<std::size_t>(y) * static_cast<std::size_t>(width_);
        os << '|';
        os.write(row, width_);
        os << "|\n";
    }
    printBorder();
}

} // namespace canvas
