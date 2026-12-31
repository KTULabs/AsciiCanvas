// Yarın buradan devam edilecek.
#include "canvas/line.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace canvas {

Line::Line(Point start, Point end, char brush, std::uint64_t id)
    : Shape(start, brush, id), end_(end) {}

void Line::draw(Canvas& canvas) const {
    const int dx = end_.x - pos_.x;
    const int dy = end_.y - pos_.y;
    const int steps = std::max(std::abs(dx), std::abs(dy)); // std::max() fonksiyonu, |dx| ve |dy| arasında hangisi büyükse onu adım sayısı olarak seçer.
    /*
    std::abs() fonksiyonu, bir sayının mutlak değerini döndürür.
    Çizgi sağdan sola veya aşağıdan yukarı çizildiğinde dx ve dy negatif olabilir. Bu nedenle 'std::abs()' kullanılır.
    */
    for (int i = 0; i <= steps; ++i) {
        const double t = steps == 0 ? 0.0 : static_cast<double>(i) / steps; // 0 ? 0.0 kontrolü başlangıç ve bitiş aynı nokta olduğunda sıfıra bölmeyi engeller ve tek bir nokta çizilir.
        const Point p{
            pos_.x + static_cast<int>(std::lround(dx * t)), // std::lround() ile en yakın tam sayıya yuvarlayıp pos_ üzerine eklenir.
            pos_.y + static_cast<int>(std::lround(dy * t))
        };
        canvas.put(p, brush_);
    }
}

void Line::move(Point delta) noexcept {
    pos_ += delta;
    end_ += delta;
}

std::unique_ptr<Shape> Line::clone() const {
    return std::make_unique<Line>(*this);
}

std::string Line::toCommand() const {
    std::ostringstream oss;
    oss << "cizgi " << pos_.x << ' ' << pos_.y << ' '
        << end_.x << ' ' << end_.y << ' ' << brush_;
    return oss.str();
}

std::string Line::typeName() const {
    return "Cizgi";
}

} // namespace canvas
