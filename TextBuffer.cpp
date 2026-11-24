#include "TextBuffer.h"
#include <fstream>

TextBuffer::TextBuffer() : filename("untitled.txt") {}

TextBuffer::TextBuffer(const std::string& file) : filename(file) {
    loadFromFile();
}

std::string TextBuffer::getFilename() const {
    return filename;
}

int TextBuffer::getLineCount() const {
    return static_cast<int>(lines.size());
}

std::string TextBuffer::getLine(int index) const {
    if (index < 0 || index >= static_cast<int>(lines.size())) {
        return "";
    }
    return lines[index];
}

void TextBuffer::addLine(const std::string& text) {
    lines.push_back(text);
}

bool TextBuffer::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    lines.clear();
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return true;
}

bool TextBuffer::saveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (size_t i = 0; i < lines.size(); ++i) {
        file << lines[i];
        if (i + 1 < lines.size()) {
            file << "\n";
        }
    }
    return true;
}
