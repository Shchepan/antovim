#include "InsertMode.h"

InsertMode::InsertMode() : EditorMode("INSERT") {}

ModeAction InsertMode::handleKey(int key, TextBuffer& buffer) {
    if (key == 27) { // Esc
        return ModeAction::NORMAL;
    }
    if (key == '\n' || key == '\r') { // Enter
        buffer.insertNewLine();
        return ModeAction::NONE;
    }
    if (key == 127 || key == 8) { // Backspace
        buffer.backspace();
        return ModeAction::NONE;
    }
    // zwykle znaki ASCII
    if (key >= 32 && key <= 126) {
        buffer.insertChar(static_cast<char>(key));
    }

    return ModeAction::NONE;
}

std::string InsertMode::getStatusBarText() const {
    return "-- " + getName() + " --";
}