#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

#include "canvas/document.hpp"
#include "canvas/stack.hpp"

namespace canvas {

// Komut döngüsünü, geri alma yığınını ve dosya işlemlerini yöneten sınıf.
class Editor {
private:
    Document document_;
    Stack<Document> history_;
    bool running_ = true;

    void pushUndoSnapshot();

public:
    Editor() = default;

    void run(std::istream& in, std::ostream& out, bool interactive = false);
    void executeStream(std::istream& in, std::ostream& out, bool singleUndoTransaction = false);
    void executeLine(const std::string& line, std::ostream& out, bool pushUndo = true);

    void undo();
    void loadSample();
    void save(const std::string& path) const;
    void load(const std::string& path, std::ostream& out);
    void exportCanvas(const std::string& path) const;
    void renderTo(std::ostream& out) const;

    const Document& document() const noexcept { return document_; }
    const Stack<Document>& history() const noexcept { return history_; }
    std::size_t historySize() const noexcept { return history_.size(); }
    bool isRunning() const noexcept { return running_; }
};

} // namespace canvas
