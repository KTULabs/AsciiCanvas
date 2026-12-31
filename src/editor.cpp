#include "canvas/editor.hpp"
#include "canvas/canvas.hpp"
#include "canvas/circle.hpp"
#include "canvas/command_parser.hpp"
#include "canvas/exceptions.hpp"
#include "canvas/line.hpp"
#include "canvas/rectangle.hpp"
#include "canvas/text.hpp"

#include <fstream>
#include <memory>
#include <optional>
#include <string>

namespace canvas {

void Editor::pushUndoSnapshot() {
    history_.push(document_); // Derin kopya kurucusu çağrılır.
}

void Editor::run(std::istream& in, std::ostream& out, bool interactive) {
    running_ = true;
    if (interactive) {
        out << "AsciiTuval " << document_.width() << 'x' << document_.height()
            << " — komut yazin (yardim: yardim)\n";
    }

    std::string line;
    while (running_) {
        if (interactive) {
            out << "> " << std::flush;
        }
        if (!std::getline(in, line)) {
            break;
        }
        try {
            executeLine(line, out, true);
        } catch (const CommandError& err) {
            // Hatalı komut programı çökertmez, geçmiş yığınına da eklenmez.
            out << err.what() << '\n';
        }
    }
}

void Editor::executeStream(std::istream& in, std::ostream& out, bool singleUndoTransaction) {
    // Tek geri alma adımında çalışacaksak yükleme öncesi durumu yedekliyoruz.
    std::optional<Document> backup;
    if (singleUndoTransaction) {
        backup = document_;
    }

    std::string line;
    try {
        while (std::getline(in, line)) {
            executeLine(line, out, !singleUndoTransaction);
        }
    } catch (...) {
        // Hata olursa belgeyi eski haline eksiksiz döndürüyoruz.
        if (backup.has_value()) {
            document_ = std::move(*backup);
        }
        throw;
    }

    if (singleUndoTransaction && backup.has_value()) {
        history_.push(std::move(*backup));
    }
}

void Editor::executeLine(const std::string& line, std::ostream& out, bool pushUndo) {
    std::optional<ParsedCommand> parsed = CommandParser::parse(line);
    if (!parsed.has_value()) {
        return;
    }

    ParsedCommand& cmd = *parsed;
    switch (cmd.type) {
    case CommandType::Help:
        out << CommandParser::helpText();
        return;

    case CommandType::Exit:
        running_ = false;
        out << "Cikis yapiliyor.\n";
        return;

    case CommandType::List:
        if (document_.empty()) {
            out << "Belgede hic sekil yok.\n";
            return;
        }
        for (std::size_t i = 0; i < document_.size(); ++i) {
            out << i << ": " << document_.at(i).toCommand() << '\n';
        }
        return;

    case CommandType::Show:
        renderTo(out);
        return;

    case CommandType::Undo:
        undo();
        out << "Geri alindi (gecmiste " << history_.size() << " adim kaldi).\n";
        return;

    case CommandType::History: {
        if (history_.empty()) {
            out << "Geri alma gecmisi bos.\n";
            return;
        }
        // Yığının yineleyicisiyle en yeniden en eskiye gezip şekil sayılarını basıyoruz.
        out << "Gecmis (en yeniden en eskiye, " << history_.size() << " adim):\n";
        std::size_t step = 0;
        for (const auto& snapshot : history_) {
            out << "  [" << step << "] " << snapshot.size() << " sekil\n";
            ++step;
        }
        return;
    }

    case CommandType::Save:
        save(cmd.filePath);
        out << "Cizim kaydedildi: " << cmd.filePath << '\n';
        return;

    case CommandType::Load:
        load(cmd.filePath, out);
        out << "Cizim yuklendi: " << cmd.filePath << '\n';
        return;

    case CommandType::Export:
        exportCanvas(cmd.filePath);
        out << "Tuval disa aktarildi: " << cmd.filePath << '\n';
        return;

    // Değiştirici komutları önce geçici kopyada uyguluyoruz; hata çıkarsa belge ve geçmiş bozulmaz.
    case CommandType::ResizeCanvas: {
        Document next = document_;
        next.resize(cmd.width, cmd.height);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Tuval boyutu guncellendi: " << document_.width() << 'x' << document_.height() << '\n';
        return;
    }

    case CommandType::AddShape: {
        Document next = document_;
        const std::size_t idx = next.add(std::move(cmd.shape));
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil eklendi: [" << idx << "] " << document_.at(idx).typeName() << '\n';
        return;
    }

    case CommandType::Clear:
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_.clear();
        out << "Tum sekiller temizlendi.\n";
        return;

    case CommandType::Remove: {
        Document next = document_;
        next.remove(cmd.target);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil silindi: " << cmd.target << '\n';
        return;
    }

    case CommandType::Move: {
        Document next = document_;
        next.move(cmd.target, cmd.point);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil tasindi: " << cmd.target << '\n';
        return;
    }

    case CommandType::BringToFront: {
        Document next = document_;
        next.bringToFront(cmd.target);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil en one getirildi: " << cmd.target << '\n';
        return;
    }

    case CommandType::SendToBack: {
        Document next = document_;
        next.sendToBack(cmd.target);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil en arkaya gonderildi: " << cmd.target << '\n';
        return;
    }

    case CommandType::Duplicate: {
        Document next = document_;
        const std::size_t idx = next.duplicate(cmd.target);
        if (pushUndo) {
            pushUndoSnapshot();
        }
        document_ = std::move(next);
        out << "Sekil kopyalandi -> yeni indis [" << idx << "]\n";
        return;
    }

    case CommandType::LoadSample:
        if (pushUndo) {
            pushUndoSnapshot();
        }
        loadSample();
        out << "Ornek cizim yuklendi.\n";
        return;
    }
}

void Editor::undo() {
    if (history_.empty()) {
        throw CommandError("geri", "Geri alinacak islem yok.");
    }
    document_ = std::move(history_.top());
    history_.pop();
}

void Editor::loadSample() {
    Document sample(40, 10);
    sample.add(std::make_unique<Rectangle>(Point{2, 1}, 12, 5, '#', false));
    sample.add(std::make_unique<Circle>(Point{26, 4}, 3, 'o'));
    sample.add(std::make_unique<Text>(Point{4, 3}, "MERHABA"));
    sample.add(std::make_unique<Line>(Point{2, 8}, Point{37, 8}, '='));

    document_ = std::move(sample);
}

void Editor::save(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw CommandError("kaydet", "Dosya yazmak icin acilamadi: " + path);
    }

    file << "tuval " << document_.width() << ' ' << document_.height() << '\n';
    for (std::size_t i = 0; i < document_.size(); ++i) {
        file << document_.at(i).toCommand() << '\n';
    }
    if (!file.good()) {
        throw CommandError("kaydet", "Dosyaya yazma sirasinda hata olustu: " + path);
    }
}

void Editor::load(const std::string& path, std::ostream& out) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw CommandError("yukle", "Dosya okunmak icin acilamadi: " + path);
    }

    // Tüm dosya yüklemesi tek bir geri alma adımı olarak kaydedilir.
    Document previous = document_;
    document_.clear();
    try {
        std::string line;
        while (std::getline(file, line)) {
            executeLine(line, out, false);
        }
    } catch (...) {
        document_ = std::move(previous);
        throw;
    }

    history_.push(std::move(previous));
}

void Editor::exportCanvas(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw CommandError("disa_aktar", "Dosya yazmak icin acilamadi: " + path);
    }
    renderTo(file);
    if (!file.good()) {
        throw CommandError("disa_aktar", "Dosyaya yazma sirasinda hata olustu: " + path);
    }
}

void Editor::renderTo(std::ostream& out) const {
    Canvas canvas(document_.width(), document_.height());
    document_.render(canvas);
    canvas.print(out);
}

} // namespace canvas
