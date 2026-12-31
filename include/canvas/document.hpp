#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "canvas/canvas.hpp"
#include "canvas/point.hpp"
#include "canvas/shape.hpp"

namespace canvas {

// Şekillere unique_ptr ile sahip olan belge sınıfı.
// Derin kopya için clone() kullanır, taşıma işlemleri = default ile sağlanır.
class Document {
private:
    int width_;
    int height_;
    std::vector<std::unique_ptr<Shape>> shapes_; // Sondaki şekil en üstte çizilir.
    std::uint64_t nextId_ = 1;

public:
    explicit Document(int width = 40, int height = 10);

    ~Document() = default;
    Document(const Document& other);
    Document& operator=(const Document& other);
    Document(Document&& other) noexcept = default;
    Document& operator=(Document&& other) noexcept = default;

    void swap(Document& other) noexcept;

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    void resize(int width, int height);

    std::size_t size() const noexcept { return shapes_.size(); }
    bool empty() const noexcept { return shapes_.empty(); }
    const Shape& at(std::size_t index) const;

    std::size_t add(std::unique_ptr<Shape> shape);
    void remove(const std::string& target);
    void move(const std::string& target, Point delta);
    void bringToFront(const std::string& target);
    void sendToBack(const std::string& target);
    std::size_t duplicate(const std::string& target);
    void clear();

    std::size_t resolveTarget(const std::string& token) const;

    void render(Canvas& canvas) const;
};

} // namespace canvas
