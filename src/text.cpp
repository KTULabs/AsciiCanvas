#include "canvas/text.hpp"
#include "canvas/exceptions.hpp"

#include <sstream>
#include <utility>

namespace canvas {

Text::Text(Point pos, std::string text, std::uint64_t id)
    : Shape(pos, text.empty() ? ' ' : text.front(), id), text_(std::move(text)) {
    if (text_.empty()) {
        throw CommandError("metin", "Metin icerigi bos olamaz.");
    }
}

void Text::draw(Canvas& canvas) const {
    for (std::size_t i = 0; i < text_.size(); ++i) {
        const Point p{pos_.x + static_cast<int>(i), pos_.y};
        canvas.put(p, text_[i]);
    }
}

std::unique_ptr<Shape> Text::clone() const {
    return std::make_unique<Text>(*this);
}

std::string Text::toCommand() const {
    std::ostringstream oss;
    oss << "metin " << pos_.x << ' ' << pos_.y << ' ' << text_;
    return oss.str();
}

std::string Text::typeName() const {
    return "Metin";
}

} // namespace canvas
