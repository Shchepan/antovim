#include "TextBuffer.h"
#include <fstream>

TextBuffer::TextBuffer()
    : filename("untitled.txt"), cursorRow(0), cursorCol(0) {
    lines.push_back("");
}

TextBuffer::TextBuffer(const std::string& file)
    : filename(file), cursorRow(0), cursorCol(0) {
    if (!loadFromFile()) {
        // jesli plik nie istnieje, zaczynamy od pustej linii
        lines.clear();
        lines.push_back("");
    }
}

void TextBuffer::clampCursor() {
    if (lines.empty()) {
        lines.push_back("");
    }
    if (cursorRow < 0) {
        cursorRow = 0;
    }
    if (cursorRow >= static_cast<int>(lines.size())) {
        cursorRow = static_cast<int>(lines.size()) - 1;
    }

    int lineLen = static_cast<int>(lines[cursorRow].length());
    if (cursorCol < 0) {
        cursorCol = 0;
    }
    if (cursorCol > lineLen) {
        cursorCol = lineLen;
    }
}

std::string TextBuffer::getFilename() const {
    return filename;
}

void TextBuffer::setFilename(const std::string& newFilename) {
    if (!newFilename.empty()) {
        filename = newFilename;
    }
}

int TextBuffer::getCursorRow() const {
    return cursorRow;
}

int TextBuffer::getCursorCol() const {
    return cursorCol;
}

void TextBuffer::setCursor(int row, int col) {
    cursorRow = row;
    cursorCol = col;
    clampCursor();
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

void TextBuffer::setLine(int index, const std::string& text) {
    if (index >= 0 && index < static_cast<int>(lines.size())) {
        lines[index] = text;
        clampCursor();
    }
}

void TextBuffer::moveLeft() {
    if (cursorCol > 0) {
        cursorCol--;
    }
}

void TextBuffer::moveRight() {
    int lineLen = static_cast<int>(lines[cursorRow].length());
    if (cursorCol < lineLen) {
        cursorCol++;
    }
}

void TextBuffer::moveUp() {
    if (cursorRow > 0) {
        cursorRow--;
        clampCursor();
    }
}

void TextBuffer::moveDown() {
    if (cursorRow < static_cast<int>(lines.size()) - 1) {
        cursorRow++;
        clampCursor();
    }
}

void TextBuffer::insertChar(char c) {
    lines[cursorRow].insert(cursorCol, 1, c);
    cursorCol++;
}

void TextBuffer::insertNewLine() {
    std::string current = lines[cursorRow];
    std::string leftPart = current.substr(0, cursorCol);
    std::string rightPart = current.substr(cursorCol);

    lines[cursorRow] = leftPart;
    lines.insert(lines.begin() + cursorRow + 1, rightPart);

    cursorRow++;
    cursorCol = 0;
}

void TextBuffer::backspace() {
    if (cursorCol > 0) {
        lines[cursorRow].erase(cursorCol - 1, 1);
        cursorCol--;
    } else if (cursorRow > 0) {
        // na poczatku linii laczymy ja z poprzednia
        int prevLen = static_cast<int>(lines[cursorRow - 1].length());
        lines[cursorRow - 1] += lines[cursorRow];
        lines.erase(lines.begin() + cursorRow);
        cursorRow--;
        cursorCol = prevLen;
    }
}

void TextBuffer::deleteChar() {
    int lineLen = static_cast<int>(lines[cursorRow].length());
    if (cursorCol < lineLen) {
        lines[cursorRow].erase(cursorCol, 1);
    }
}

void TextBuffer::deleteLine() {
    if (lines.size() > 1) {
        lines.erase(lines.begin() + cursorRow);
    } else {
        lines[0].clear();
    }
    clampCursor();
}

bool TextBuffer::findText(const std::string& query, int& foundRow, int& foundCol) const {
    if (query.empty()) {
        return false;
    }

    // szuka pierwszego wystapienia od poczatku pliku
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        size_t pos = lines[i].find(query);
        if (pos != std::string::npos) {
            foundRow = i;
            foundCol = static_cast<int>(pos);
            return true;
        }
    }
    return false;
}

bool TextBuffer::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    lines.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }

    if (lines.empty()) {
        lines.push_back("");
    }

    cursorRow = 0;
    cursorCol = 0;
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
