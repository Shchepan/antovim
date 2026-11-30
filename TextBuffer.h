#ifndef TEXTBUFFER_H
#define TEXTBUFFER_H

#include <string>
#include <vector>

class TextBuffer {
private:
    std::vector<std::string> lines;
    std::string filename;
    int cursorRow;
    int cursorCol;

    // pilnuje zeby kursor nie wyszedl poza tekst
    void clampCursor();

public:
    TextBuffer();
    TextBuffer(const std::string& file);

    std::string getFilename() const;
    void setFilename(const std::string& newFilename);

    int getCursorRow() const;
    int getCursorCol() const;
    void setCursor(int row, int col);

    int getLineCount() const;
    std::string getLine(int index) const;
    void setLine(int index, const std::string& text);

    void moveLeft();
    void moveRight();
    void moveUp();
    void moveDown();

    void insertChar(char c);
    void insertNewLine();
    void backspace();
    void deleteChar();
    void deleteLine();
    bool findText(const std::string& query, int& foundRow, int& foundCol) const;

    bool loadFromFile();
    bool saveToFile() const;
};

#endif