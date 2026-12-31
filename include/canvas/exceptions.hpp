#pragma once

#include <stdexcept>
#include <string>
#include <utility> // std::move için

namespace canvas {

// Komut ayrıştırma ve doğrulama hatalarını taşıyan özel istisna sınıfı.
class CommandError : public std::runtime_error {
private:
    std::string command_;
    std::string reason_;

public:
    // Hata mesajını taban sınıfa iletir; string parametrelerini kopyalamadan taşır.
    CommandError(std::string command, std::string reason)
        : std::runtime_error("[HATA - " + command + "]: " + reason),
          command_(std::move(command)),
          reason_(std::move(reason)) {}

    const std::string& command() const noexcept { return command_; }
    const std::string& reason() const noexcept { return reason_; }
};

} // namespace canvas
