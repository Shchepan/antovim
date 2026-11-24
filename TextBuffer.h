#ifndef TEXTBUFFER_H
#define TEXTBUFFER_H

#include <string>
#include <vector>

class TextBuffer {
private:
    std::vector<std::string> lines;
    std::string filename;

public:
    TextBuffer();
    TextBuffer(const std::string& file);

    std::string getFilename() const;
    int getLineCount() const;
    std::string getLine(int index) const;

    void addLine(const std::string& text);
    bool loadFromFile();
    bool saveToFile() const;
};

#endif
