#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "canvas/canvas.hpp"
#include "canvas/point.hpp"

namespace canvas {

// Tüm şekillerinin ortak özelliklerini ve arayüzünü tanımlayan soyut taban sınıf.
class Shape {
protected:
    std::uint64_t id_; // uint64_t: 64 bitlik işaretsiz (sadece 0 ve pozitif tamsayılar) tamsayı türüdür.
    Point pos_;
    char brush_;

    // Alt sınıflar klonlanırken kopyalanabilsin ama dışarıdan doğrudan dilimlenmesin diye protected.

    /*
    Shape(const Shape& other)
        : pos_(other.pos_),
          brush_(other.brush_),
          id_(other.id_) {} 
    */

    Shape(const Shape&) = default;
    Shape& operator=(const Shape&) = default;
    Shape(Shape&&) noexcept = default;
    Shape& operator=(Shape&&) noexcept = default;

public:
    Shape(Point pos, char brush, std::uint64_t id = 0) noexcept;
    // Sanal yıkıcı olmazsa unique_ptr<Shape> ile alt sınıfı silmek tanımsız davranışa yol açar.
    virtual ~Shape() = default;

    std::uint64_t id() const noexcept { return id_; }
    void setId(std::uint64_t id) noexcept { id_ = id; }
    Point pos() const noexcept { return pos_; }
    char brush() const noexcept { return brush_; }

    virtual void move(Point delta) noexcept;

    virtual void draw(Canvas& canvas) const = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual std::string toCommand() const = 0;
    virtual std::string typeName() const = 0;
};

} // namespace canvas
