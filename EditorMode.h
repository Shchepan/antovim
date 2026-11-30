#ifndef EDITORMODE_H
#define EDITORMODE_H

#include <string>
#include "TextBuffer.h"

enum class ModeAction {
    NONE,
    SWITCH_TO_NORMAL,
    SWITCH_TO_INSERT,
    SWITCH_TO_COMMAND_COLON,
    SWITCH_TO_COMMAND_SEARCH,
    QUIT
};

enum SpecialKey {
    KEY_ESC = 27,
    KEY_ENTER_KEY = 10,
    KEY_BACKSPACE_KEY = 127,
    KEY_ARROW_UP = 1001,
    KEY_ARROW_DOWN = 1002,
    KEY_ARROW_LEFT = 1003,
    KEY_ARROW_RIGHT = 1004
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