#include <cassert>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "canvas/canvas.hpp"
#include "canvas/circle.hpp"
#include "canvas/command_parser.hpp"
#include "canvas/document.hpp"
#include "canvas/editor.hpp"
#include "canvas/exceptions.hpp"
#include "canvas/line.hpp"
#include "canvas/point.hpp"
#include "canvas/rectangle.hpp"
#include "canvas/stack.hpp"
#include "canvas/text.hpp"

using namespace canvas;

namespace {

void testPoint() {
    Point a(3, 4);
    Point b(2, -1);
    assert((a + b) == Point(5, 3));
    assert((a - b) == Point(1, 5));
    a += b;
    assert(a == Point(5, 3));

    std::istringstream iss("12 -7");
    Point parsed;
    assert(iss >> parsed);
    assert(parsed == Point(12, -7));
}

void testCanvas() {
    Canvas c(5, 3, '.');
    assert(c.width() == 5 && c.height() == 3);
    assert(c.inBounds(Point(0, 0)) && c.inBounds(Point(4, 2)));
    assert(!c.inBounds(Point(-1, 0)) && !c.inBounds(Point(5, 3)));

    c.put(Point(1, 1), '#');
    c.put(Point(99, 99), 'X'); // Tuval disi sessizce kirpilir.
    assert(c.get(Point(1, 1)) == '#');
    assert(c.get(Point(-1, -1)) == '\0');

    // Çerçeveli basım kontrolü.
    std::ostringstream oss;
    c.print(oss);
    assert(oss.str() ==
           "+-----+\n"
           "|.....|\n"
           "|.#...|\n"
           "|.....|\n"
           "+-----+\n");

    c.clear();
    assert(c.get(Point(1, 1)) == '.');

    bool threw = false;
    try {
        Canvas invalid(0, 5);
    } catch (const CommandError& err) {
        threw = true;
        assert(err.command() == "tuval");
    }
    assert(threw);
}

void testShapes() {
    Canvas c(40, 12, ' ');

    // Cerceve (ici bos dikdortgen).
    Rectangle frame(Point(2, 1), 6, 4, '#', false);
    frame.draw(c);
    assert(c.get(Point(2, 1)) == '#');
    assert(c.get(Point(7, 4)) == '#');
    assert(c.get(Point(3, 2)) == ' ');
    assert(frame.toCommand() == "cerceve 2 1 6 4 #");

    // Dolu dikdortgen.
    Rectangle filled(Point(10, 1), 3, 2, '*', true);
    filled.draw(c);
    assert(c.get(Point(11, 2)) == '*');
    assert(filled.toCommand() == "dikdortgen 10 1 3 2 *");

    // Daire: terminal en/boy olcekli cizim.
    Circle circle(Point(26, 4), 3, 'o');
    circle.draw(c);
    assert(c.get(Point(26, 1)) == 'o');
    assert(circle.toCommand() == "daire 26 4 3 o");

    // Cizgi: egimli, tek nokta (sifira bolme yok) ve move() ile iki uc tasima.
    Line diag(Point(0, 0), Point(9, 3), '*');
    diag.draw(c);
    assert(c.get(Point(0, 0)) == '*');
    assert(c.get(Point(9, 3)) == '*');

    Line dot(Point(5, 5), Point(5, 5), '+');
    dot.draw(c);
    assert(c.get(Point(5, 5)) == '+');

    auto movedLine = diag.clone();
    movedLine->move(Point(2, 1));
    assert(movedLine->toCommand() == "cizgi 2 1 11 4 *");
    assert(diag.toCommand() == "cizgi 0 0 9 3 *"); // Orijinal etkilenmez.

    // Metin.
    Text text(Point(4, 3), "MERHABA");
    text.draw(c);
    assert(c.get(Point(4, 3)) == 'M');
    assert(c.get(Point(10, 3)) == 'A');
    assert(text.toCommand() == "metin 4 3 MERHABA");
}

void testStack() {
    Stack<int> s;
    assert(s.empty() && s.size() == 0);

    bool threwPop = false;
    try {
        s.pop();
    } catch (const std::underflow_error&) {
        threwPop = true;
    }
    assert(threwPop);

    s.push(10);
    s.push(20);
    s.push(30);
    assert(s.size() == 3 && s.top() == 30);

    // const_iterator tepeden tabana (en yeniden en eskiye) gezmeli.
    std::vector<int> values;
    for (int v : s) {
        values.push_back(v);
    }
    assert((values == std::vector<int>{30, 20, 10}));

    // Derin kopya ve kendine atama kontrolu.
    Stack<int> copy(s);
    s.pop();
    assert(s.top() == 20 && copy.top() == 30);

    copy.swap(copy);
    assert(copy.size() == 3);

    Stack<int> moved(std::move(copy));
    assert(moved.size() == 3 && copy.empty());

    // Iteratif yikici testi: 100.000 eleman stack overflow yapmamali.
    Stack<int> deep;
    for (int i = 0; i < 100000; ++i) {
        deep.push(i);
    }
    assert(deep.size() == 100000);
    deep.clear();
    assert(deep.empty());
}

void testDocumentRuleOf5() {
    Document doc(30, 15);
    doc.add(std::make_unique<Rectangle>(Point(1, 1), 10, 5, '#', true));
    doc.add(std::make_unique<Rectangle>(Point(2, 2), 4, 2, '*', true));
    doc.add(std::make_unique<Text>(Point(3, 2), "ABC"));

    // Gecersiz veya sinir disi hedefler CommandError firlatmali.
    bool threwBad = false;
    try {
        doc.remove("metin_hedef");
    } catch (const CommandError&) {
        threwBad = true;
    }
    assert(threwBad);

    doc.remove("0");
    assert(doc.size() == 2);
    assert(doc.at(0).toCommand() == "dikdortgen 2 2 4 2 *");
    assert(doc.at(1).toCommand() == "metin 3 2 ABC");

    // Derin kopya bagimsizligi (Rule of 5).
    Document copy = doc;
    copy.move("0", Point(5, 5));
    assert(copy.at(0).pos() == Point(7, 7));
    assert(doc.at(0).pos() == Point(2, 2));

    // Kopya atama ve katman islemleri.
    Document assigned;
    assigned = copy;
    assert(assigned.size() == 2);
    assigned.bringToFront("0");
    assert(assigned.at(1).toCommand() == "dikdortgen 7 7 4 2 *");
    assigned.sendToBack("1");
    assert(assigned.at(0).toCommand() == "dikdortgen 7 7 4 2 *");
}

void testErrorsAndHistory() {
    Editor editor;
    std::ostringstream out;
    editor.executeLine("dikdortgen 1 1 4 4 #", out);
    assert(editor.document().size() == 1 && editor.historySize() == 1);

    const std::vector<std::string> badCommands = {
        "dikdortgen 1 1 0 4 #",
        "cerceve 1 1 -2 4 #",
        "daire 5 5 -3 o",
        "ad 0 kutu",
        "doldur 1 1 .",
        "sec 1 1",
        "sirala alan",
        "sil olmayan_sekil",
        "tasi 0 5",
        "gecersiz_komut"
    };

    for (const auto& cmd : badCommands) {
        bool caught = false;
        try {
            editor.executeLine(cmd, out);
        } catch (const CommandError& err) {
            caught = true;
            assert(!err.command().empty() && !err.reason().empty());
        }
        assert(caught);
        assert(editor.historySize() == 1); // Hatali komut gecmisi kirletmez.
    }

    editor.executeLine("cerceve 2 2 5 4 +", out);
    std::ostringstream histOut;
    editor.executeLine("gecmis", histOut);
    assert(histOut.str().find("[0] 1 sekil") != std::string::npos);
    assert(histOut.str().find("[1] 0 sekil") != std::string::npos);
}

void testFilePersistence() {
    Editor editor;
    std::ostringstream out;

    editor.executeLine("tuval 30 12", out);
    editor.executeLine("cerceve 1 1 10 6 #", out);
    editor.executeLine("daire 20 5 2 o", out);
    editor.executeLine("metin 2 2 TEST", out);
    editor.executeLine("cizgi 1 9 20 9 =", out);

    const std::string scenePath = "/tmp/ascii_tuval_iskelet_scene.txt";
    const std::string exportPath = "/tmp/ascii_tuval_iskelet_export.txt";

    editor.executeLine("kaydet " + scenePath, out);
    editor.executeLine("disa_aktar " + exportPath, out);

    Editor loaded;
    loaded.executeLine("ornek", out);
    const std::size_t beforeCount = loaded.document().size();
    const std::size_t histBefore = loaded.historySize();

    loaded.executeLine("yukle " + scenePath, out);
    assert(loaded.document().size() == 4);
    assert(loaded.historySize() == histBefore + 1); // Tum yukleme tek geri adimidir.

    std::ostringstream origRender, loadedRender;
    editor.renderTo(origRender);
    loaded.renderTo(loadedRender);
    assert(origRender.str() == loadedRender.str());

    loaded.executeLine("geri", out);
    assert(loaded.document().size() == beforeCount);

    std::remove(scenePath.c_str());
    std::remove(exportPath.c_str());
}

} // namespace

int main() {
    testPoint();
    testCanvas();
    testShapes();
    testStack();
    testDocumentRuleOf5();
    testErrorsAndHistory();
    testFilePersistence();

    std::cout << "Tum Z1-Z6 ve E2, E5 testleri basariyla gecti!\n";
    return 0;
}
