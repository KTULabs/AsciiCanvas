#include "canvas/point.hpp"

#include <istream>
#include <ostream>

namespace canvas {

// Akışı geri döndürdüğü için giris >> p >> genislik gibi zincirleme okuma yapılabiliyor.
std::istream& operator>>(std::istream& is, Point& p) {
    return is >> p.x >> p.y;
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << '(' << p.x << ", " << p.y << ')';
}

} // namespace canvas
