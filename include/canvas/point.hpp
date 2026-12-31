#pragma once

#include <iosfwd> // Sadece std::istream ve std::ostream tiplerini kullanacağımız için <iosfwd> iyi bir pratiktir.

namespace canvas {

// 2B tam sayı koordinatı. Ekstra bellek tutmadığı için kopya/yıkıcı yazmaya gerek yok.
struct Point {
    int x = 0;
    int y = 0;

    constexpr Point() noexcept = default;
    constexpr Point(int xCoord, int yCoord) noexcept : x(xCoord), y(yCoord) {}

    constexpr Point operator+(const Point& other) const noexcept {
        return Point{x + other.x, y + other.y};
    }

    constexpr Point operator-(const Point& other) const noexcept {
        return Point{x - other.x, y - other.y};
    }

    Point& operator+=(const Point& other) noexcept {
        x += other.x;
        y += other.y;
        return *this;
    }

    // = default sayesinde x ve y alanlarını sırayla karşılaştırır.
    constexpr bool operator==(const Point& other) const noexcept = default;
};

std::istream& operator>>(std::istream& is, Point& p);
std::ostream& operator<<(std::ostream& os, const Point& p);

} // namespace canvas
