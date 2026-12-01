#ifndef EDITORMODE_H
#define EDITORMODE_H

#include <string>
#include "TextBuffer.h"

enum class ModeAction {
    NONE,
    NORMAL,
    INSERT,
    COLON,
    SEARCH,
    QUIT
};

class EditorMode {
private:
    std::string name;

public:
    EditorMode(const std::string& modeName);
    virtual ~EditorMode() = default;

    std::string getName() const;

    virtual ModeAction handleKey(int key, TextBuffer& buffer) = 0;
    virtual std::string getStatusBarText() const = 0;
};

#endif