#include <iostream>

#include "canvas/editor.hpp"

int main() {
    canvas::Editor editor;
    editor.run(std::cin, std::cout, true);
    return 0;
}
