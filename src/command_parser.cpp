#include "canvas/command_parser.hpp"
#include "canvas/circle.hpp"
#include "canvas/exceptions.hpp"
#include "canvas/line.hpp"
#include "canvas/rectangle.hpp"
#include "canvas/text.hpp"

#include <cctype>
#include <sstream>
#include <utility>

namespace canvas {

namespace {

std::string trim(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

int parseInt(std::istream& is, const std::string& cmd, const std::string& paramName) {
    int value = 0;
    if (!(is >> value)) {
        throw CommandError(cmd, "Eksik veya gecersiz tam sayi parametresi: " + paramName);
    }
    return value;
}

Point parsePoint(std::istream& is, const std::string& cmd, const std::string& paramName) {
    Point p;
    // Nokta::operator>> doğrudan kullanılır.
    if (!(is >> p)) {
        throw CommandError(cmd, "Eksik veya gecersiz nokta parametresi: " + paramName);
    }
    return p;
}

std::string parseToken(std::istream& is, const std::string& cmd, const std::string& paramName) {
    std::string token;
    if (!(is >> token)) {
        throw CommandError(cmd, "Eksik parametre: " + paramName);
    }
    return token;
}

char parseSingleChar(const std::string& token, const std::string& cmd) {
    if (token.size() != 1) {
        throw CommandError(cmd, "Tek bir cizim karakteri bekleniyordu: " + token);
    }
    return token[0];
}

void ensureNoTrailing(std::istream& is, const std::string& cmd) {
    std::string extra;
    if (is >> extra) {
        throw CommandError(cmd, "Beklenmeyen fazla parametre: " + extra);
    }
}

bool parseFillFlag(const std::string& token, const std::string& cmd) {
    if (token == "dolu") {
        return true;
    }
    if (token == "bos") {
        return false;
    }
    throw CommandError(cmd, "Gecersiz dolgu modu (beklenen: dolu veya bos): " + token);
}

} // namespace

// Şekil parametrelerini doğrudan verilen akıştan okur; böylece testlerde de aynı fonksiyon çalışır.
std::unique_ptr<Shape> CommandParser::readShape(const std::string& cmd, std::istream& input) {
    if (cmd == "dikdortgen" || cmd == "cerceve") {
        const Point pos = parsePoint(input, cmd, "x y");
        const int w = parseInt(input, cmd, "genislik");
        const int h = parseInt(input, cmd, "yukseklik");
        char ch = '#';
        bool filled = (cmd == "dikdortgen");

        std::string opt1;
        if (input >> opt1) {
            if (cmd == "dikdortgen" && (opt1 == "dolu" || opt1 == "bos")) {
                filled = parseFillFlag(opt1, cmd);
            } else {
                ch = parseSingleChar(opt1, cmd);
                std::string opt2;
                if (cmd == "dikdortgen" && (input >> opt2)) {
                    filled = parseFillFlag(opt2, cmd);
                }
            }
        }
        ensureNoTrailing(input, cmd);
        return std::make_unique<Rectangle>(pos, w, h, ch, filled);
    }
    if (cmd == "daire") {
        const Point center = parsePoint(input, cmd, "cx cy");
        const int r = parseInt(input, cmd, "yaricap");
        char ch = 'o';
        std::string opt;
        if (input >> opt) {
            ch = parseSingleChar(opt, cmd);
        }
        ensureNoTrailing(input, cmd);
        return std::make_unique<Circle>(center, r, ch);
    }
    if (cmd == "cizgi") {
        const Point start = parsePoint(input, cmd, "x1 y1");
        const Point end = parsePoint(input, cmd, "x2 y2");
        char ch = '*';
        std::string opt;
        if (input >> opt) {
            ch = parseSingleChar(opt, cmd);
        }
        ensureNoTrailing(input, cmd);
        return std::make_unique<Line>(start, end, ch);
    }
    if (cmd == "metin") {
        const Point pos = parsePoint(input, cmd, "x y");
        std::string textContent;
        std::getline(input >> std::ws, textContent);
        if (textContent.empty()) {
            throw CommandError(cmd, "Eksik parametre: metin icerigi");
        }
        return std::make_unique<Text>(pos, std::move(textContent));
    }
    return nullptr;
}

std::optional<ParsedCommand> CommandParser::parse(const std::string& rawLine) {
    const std::string line = trim(rawLine);
    // Boş satırlar ve '#' ile başlayan yorum satırları sessizce atlanır.
    if (line.empty() || line[0] == '#') {
        return std::nullopt;
    }

    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    ParsedCommand result;

    // Önce şekil üreticiye sor; şekil komutuysa ayrıştırma burada biter.
    if (auto shape = readShape(cmd, iss)) {
        result.type = CommandType::AddShape;
        result.shape = std::move(shape);
        return result;
    }

    if (cmd == "yardim" || cmd == "?") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::Help;
        return result;
    }
    if (cmd == "cikis" || cmd == "q") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::Exit;
        return result;
    }
    if (cmd == "tuval") {
        result.type = CommandType::ResizeCanvas;
        result.width = parseInt(iss, cmd, "genislik");
        result.height = parseInt(iss, cmd, "yukseklik");
        ensureNoTrailing(iss, cmd);
        if (result.width <= 0 || result.height <= 0) {
            throw CommandError(cmd, "Tuval genisligi ve yuksekligi pozitif olmalidir.");
        }
        return result;
    }
    if (cmd == "liste") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::List;
        return result;
    }
    if (cmd == "ciz") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::Show;
        return result;
    }
    if (cmd == "temizle") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::Clear;
        return result;
    }
    if (cmd == "sil") {
        result.type = CommandType::Remove;
        result.target = parseToken(iss, cmd, "hedef");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "tasi") {
        result.type = CommandType::Move;
        result.target = parseToken(iss, cmd, "hedef");
        result.point = parsePoint(iss, cmd, "dx dy");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "one") {
        result.type = CommandType::BringToFront;
        result.target = parseToken(iss, cmd, "hedef");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "arkaya") {
        result.type = CommandType::SendToBack;
        result.target = parseToken(iss, cmd, "hedef");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "kopyala") {
        result.type = CommandType::Duplicate;
        result.target = parseToken(iss, cmd, "hedef");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "geri") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::Undo;
        return result;
    }
    if (cmd == "gecmis") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::History;
        return result;
    }
    if (cmd == "ornek") {
        ensureNoTrailing(iss, cmd);
        result.type = CommandType::LoadSample;
        return result;
    }
    if (cmd == "kaydet") {
        result.type = CommandType::Save;
        result.filePath = parseToken(iss, cmd, "dosya");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "yukle") {
        result.type = CommandType::Load;
        result.filePath = parseToken(iss, cmd, "dosya");
        ensureNoTrailing(iss, cmd);
        return result;
    }
    if (cmd == "disa_aktar") {
        result.type = CommandType::Export;
        result.filePath = parseToken(iss, cmd, "dosya");
        ensureNoTrailing(iss, cmd);
        return result;
    }

    throw CommandError(cmd, "Bilinmeyen komut. Yardim icin 'yardim' yazin.");
}

std::string CommandParser::helpText() {
    return
        "=== AsciiTuval Komutlari ===\n"
        "  tuval <g> <y>                               Tuval boyutunu degistirir\n"
        "  dikdortgen <x> <y> <g> <y> [f] [dolu|bos]   Dolu dikdortgen ekler\n"
        "  cerceve <x> <y> <g> <y> [f]                 Cerceve (ici bos dikdortgen) ekler\n"
        "  daire <cx> <cy> <r> [f]                     Daire ekler\n"
        "  cizgi <x1> <y1> <x2> <y2> [f]               Cizgi ekler\n"
        "  metin <x> <y> <yazi>                        Metin ekler\n"
        "  tasi <indis> <dx> <dy>                      Sekli tasir\n"
        "  sil <indis>                                 Sekli siler\n"
        "  one <indis>                                 Sekli en one getirir\n"
        "  arkaya <indis>                              Sekli en arkaya gonderir\n"
        "  kopyala <indis>                             Sekli bagimsiz kopyalar\n"
        "  liste                                       Sekilleri ve komutlarini listeler\n"
        "  ciz                                         Tuvali cerceveli ekrana basar\n"
        "  temizle                                     Tum sekilleri temizler\n"
        "  geri                                        Son degisikligi geri alir\n"
        "  gecmis                                      Geri alma yiginini listeler\n"
        "  ornek                                       Ornek cizimi yukler\n"
        "  kaydet <dosya>                              Cizimi dosyaya kaydeder\n"
        "  yukle <dosya>                               Cizimi dosyadan yukler\n"
        "  disa_aktar <dosya>                          Tuvali metin dosyasina yazar\n"
        "  yardim                                      Bu yardim metnini gosterir\n"
        "  cikis                                       Programdan cikar\n";
}

} // namespace canvas
