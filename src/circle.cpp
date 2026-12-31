#include "canvas/circle.hpp"
#include "canvas/exceptions.hpp"

#include <cmath>
#include <sstream>

namespace canvas {

Circle::Circle(Point center, int radius, char brush, std::uint64_t id)
    : Shape(center, brush, id),
      radius_(radius) {
    if (radius <= 0) {
        throw CommandError("daire", "Yaricap pozitif olmalidir.");
    }
}

void Circle::draw(Canvas& canvas) const {
    /*
    Terminal karakterleri yaklaşık iki kat uzun olduğu için yatay uzaklığı 2'ye
    bölerek ölçüyoruz; yoksa daire ekranda dikey uzamış gibi duruyor.
    Merkezden sola -xRange, sağa +xRange; yukarı -yRange, aşağı +yRange gidilir.
    */
    const int xRange = radius_ * 2 + 1;
    const int yRange = radius_ + 1;

    for (int dy = -yRange; dy <= yRange; ++dy) {
        for (int dx = -xRange; dx <= xRange; ++dx) {
            const double scaledX = static_cast<double>(dx) / 2.0;
            // Pisagor ile merkeze olan uzaklığı bulup çember kenarına yakın olanları boyuyoruz.
            const double dist = std::sqrt(scaledX * scaledX + static_cast<double>(dy * dy));
            if (std::abs(dist - static_cast<double>(radius_)) <= 0.5) {
                canvas.put(pos_ + Point{dx, dy}, brush_);
            }
        }
    }
}

std::unique_ptr<Shape> Circle::clone() const {
    return std::make_unique<Circle>(*this);
}

// bkz. Rectangle::toCommand
std::string Circle::toCommand() const {
    std::ostringstream oss;
    oss << "daire "
        << pos_.x << ' ' << pos_.y << ' '
        << radius_ << ' ' << brush_;
    return oss.str();
}

std::string Circle::typeName() const {
    return "Daire";
}

} // namespace canvas
