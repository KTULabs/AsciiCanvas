#pragma once

#include <iosfwd>
#include <memory>
#include <optional>
#include <string>

#include "canvas/point.hpp"
#include "canvas/shape.hpp"

namespace canvas {

enum class CommandType {
    Help,
    Exit,
    ResizeCanvas,
    AddShape,
    List,
    Show,
    Clear,
    Remove,
    Move,
    BringToFront,
    SendToBack,
    Duplicate,
    Undo,
    History,
    LoadSample,
    Save,
    Load,
    Export
};

struct ParsedCommand {
    CommandType type = CommandType::Help;
    std::unique_ptr<Shape> shape;
    std::string target;
    std::string name;
    std::string filePath;
    Point point{};
    int width = 0;
    int height = 0;
    bool ascending = true;
};

// Durum tutmayan komut ayrıştırıcı ve şekil üretici.
class CommandParser {
public:
    static std::unique_ptr<Shape> readShape(const std::string& cmd, std::istream& input);
    static std::optional<ParsedCommand> parse(const std::string& line);
    static std::string helpText();
};

} // namespace canvas
