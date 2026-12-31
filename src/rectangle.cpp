#include "canvas/rectangle.hpp"
#include "canvas/exceptions.hpp"

#include <sstream>

namespace canvas {

Rectangle::Rectangle(Point pos, int width, int height, char brush, bool filled, std::uint64_t id)
    : Shape(pos, brush, id),
      width_(width),
      height_(height),
      filled_(filled) {
    if (width <= 0 || height <= 0) {
        throw CommandError(filled ? "dikdortgen" : "cerceve",
                           "Genislik ve yukseklik pozitif olmalidir.");
    }
}

/*
Çerçeve ise kenarları çizdiriyoruz.
Dikdörtgen ise kenarlarla beraber içini de doldurur.
*/
void Rectangle::draw(Canvas& canvas) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (filled_ || y == 0 || y == height_ - 1 || x == 0 || x == width_ - 1) {
                canvas.put(pos_ + Point{x, y}, brush_);
            }
        }
    }
}

// Taban sınıf (Shape) işaretçisi üzerinden nesnenin gerçek türünü bilmeden bağımsız bir kopyasını üretir.
std::unique_ptr<Shape> Rectangle::clone() const {
    return std::make_unique<Rectangle>(*this);
}

/*
std::ostringstream oss -> RAM'deki görünmez bir metin kutusuna yazar.
Kaydetme, Listeleme, Geri Al kısımlarında lazım olacakları için tek bir std::string içinde toplar.
*/
std::string Rectangle::toCommand() const {
    std::ostringstream oss;
    oss << (filled_ ? "dikdortgen " : "cerceve ")
        << pos_.x << ' ' << pos_.y << ' '
        << width_ << ' ' << height_ << ' ' << brush_;
    return oss.str();
}

std::string Rectangle::typeName() const {
    return filled_ ? "Dikdortgen (Dolu)" : "Cerceve (Bos)";
}

} // namespace canvas
