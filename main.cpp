#include <iostream>
#include "TextBuffer.h"

int main() {
    TextBuffer buffer("test.txt");
    buffer.addLine("AntoVim - start projektu");

    std::cout << "Plik: " << buffer.getFilename() << "\n";
    for (int i = 0; i < buffer.getLineCount(); ++i) {
        std::cout << (i + 1) << " | " << buffer.getLine(i) << "\n";
    }

    return 0;
}
