#pragma once

#include <iosfwd>
#include <memory>

#include "canvas/point.hpp"

namespace canvas {

// 2B karakter tuvali.
class Canvas {
private:
    // Üye sırası kurucu başlatma listesiyle aynı olmalı (-Wreorder uyarısını önler).
    int width_;
    int height_;
    char background_;
    std::unique_ptr<char[]> buffer_;

public:
    Canvas(int width, int height, char background = ' ');

    // Nesnenin durumunu değiştirmez (const) ve istisna fırlatmaz (noexcept).
    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    char background() const noexcept { return background_; }

    void clear();
    void clear(char fill);

    bool inBounds(Point p) const noexcept;
    void put(Point p, char ch) noexcept;
    char get(Point p) const noexcept;
    void print(std::ostream& os) const;
};

} // namespace canvas
