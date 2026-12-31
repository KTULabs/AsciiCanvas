#include "canvas/document.hpp"
#include "canvas/exceptions.hpp"

#include <cctype>
#include <cstdlib>
#include <utility>

namespace canvas {

namespace {

bool tryParseNonNegativeInt(const std::string& token, std::size_t& out) {
    if (token.empty()) {
        return false;
    }
    for (unsigned char ch : token) {
        if (!std::isdigit(ch)) {
            return false;
        }
    }
    char* endPtr = nullptr;
    const unsigned long long val = std::strtoull(token.c_str(), &endPtr, 10);
    if (endPtr == token.c_str() || *endPtr != '\0') {
        return false;
    }
    out = static_cast<std::size_t>(val);
    return true;
}

bool isIntegerLike(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token.size() == 1) {
            return false;
        }
        start = 1;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

} // namespace

Document::Document(int width, int height)
    : width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        throw CommandError("tuval", "Tuval genisligi ve yuksekligi pozitif olmalidir.");
    }
}

// Derin kopya kurucusu: her şekli clone() ile ayrı ayrı kopyalar.
Document::Document(const Document& other)
    : width_(other.width_),
      height_(other.height_),
      nextId_(other.nextId_) {
    shapes_.reserve(other.shapes_.size());
    for (const auto& shape : other.shapes_) {
        shapes_.push_back(shape->clone());
    }
}

// Kopyala-ve-değiştir: kopyalama yarıda kalırsa mevcut belge zarar görmez.
Document& Document::operator=(const Document& other) {
    if (this != &other) {
        Document copy(other);
        swap(copy);
    }
    return *this;
}

void Document::swap(Document& other) noexcept {
    std::swap(width_, other.width_);
    std::swap(height_, other.height_);
    shapes_.swap(other.shapes_);
    std::swap(nextId_, other.nextId_);
}

void Document::resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw CommandError("tuval", "Tuval genisligi ve yuksekligi pozitif olmalidir.");
    }
    width_ = width;
    height_ = height;
}

const Shape& Document::at(std::size_t index) const {
    if (index >= shapes_.size()) {
        throw CommandError("sekil", "Sekil indisi aralik disinda.");
    }
    return *shapes_[index];
}

std::size_t Document::add(std::unique_ptr<Shape> shape) {
    if (!shape) {
        throw CommandError("sekil", "Bos sekil eklenemez.");
    }
    shape->setId(nextId_++);
    shapes_.push_back(std::move(shape));
    return shapes_.size() - 1;
}

void Document::remove(const std::string& target) {
    const std::size_t idx = resolveTarget(target);
    shapes_.erase(shapes_.begin() + static_cast<std::ptrdiff_t>(idx));
}

void Document::move(const std::string& target, Point delta) {
    const std::size_t idx = resolveTarget(target);
    shapes_[idx]->move(delta);
}

void Document::bringToFront(const std::string& target) {
    const std::size_t idx = resolveTarget(target);
    if (idx + 1 >= shapes_.size()) {
        return;
    }
    std::unique_ptr<Shape> selected = std::move(shapes_[idx]);
    for (std::size_t i = idx; i + 1 < shapes_.size(); ++i) {
        shapes_[i] = std::move(shapes_[i + 1]);
    }
    shapes_.back() = std::move(selected);
}

void Document::sendToBack(const std::string& target) {
    const std::size_t idx = resolveTarget(target);
    if (idx == 0) {
        return;
    }
    std::unique_ptr<Shape> selected = std::move(shapes_[idx]);
    for (std::size_t i = idx; i > 0; --i) {
        shapes_[i] = std::move(shapes_[i - 1]);
    }
    shapes_.front() = std::move(selected);
}

std::size_t Document::duplicate(const std::string& target) {
    const std::size_t idx = resolveTarget(target);
    std::unique_ptr<Shape> copy = shapes_[idx]->clone();
    copy->setId(nextId_++); // Kopyalanan şekle yeni bir ID veriyoruz.
    shapes_.push_back(std::move(copy));
    return shapes_.size() - 1;
}

void Document::clear() {
    shapes_.clear();
}

// Hedef parametresini yalnızca sayısal şekil indisi olarak çözer.
std::size_t Document::resolveTarget(const std::string& token) const {
    if (token.empty()) {
        throw CommandError("hedef", "Hedef sekil indisi belirtilmedi.");
    }

    if (!isIntegerLike(token)) {
        throw CommandError("hedef", "Gecersiz sekil indisi (tam sayi bekleniyordu): " + token);
    }

    std::size_t idx = 0;
    if (!tryParseNonNegativeInt(token, idx)) {
        throw CommandError("hedef", "Sekil indisi negatif olamaz: " + token);
    }
    if (idx >= shapes_.size()) {
        throw CommandError("hedef", "Sekil indisi aralik disinda: " + token);
    }
    return idx;
}

void Document::render(Canvas& canvas) const {
    canvas.clear();
    for (const auto& shape : shapes_) {
        shape->draw(canvas);
    }
}

} // namespace canvas
