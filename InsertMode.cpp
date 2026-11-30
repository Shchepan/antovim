#include "InsertMode.h"

InsertMode::InsertMode() : EditorMode("INSERT") {}

ModeAction InsertMode::handleKey(int key, TextBuffer& buffer) {
    if (key == KEY_ESC) {
        return ModeAction::SWITCH_TO_NORMAL;
    }
    if (key == KEY_ENTER_KEY || key == '\r') {
        buffer.insertNewLine();
        return ModeAction::NONE;
    }
    if (key == KEY_BACKSPACE_KEY || key == 8) {
        buffer.backspace();
        return ModeAction::NONE;
    }
    if (key == KEY_ARROW_LEFT) {
        buffer.moveLeft();
        return ModeAction::NONE;
    }
    if (key == KEY_ARROW_RIGHT) {
        buffer.moveRight();
        return ModeAction::NONE;
    }
    if (key == KEY_ARROW_UP) {
        buffer.moveUp();
        return ModeAction::NONE;
    }
    if (key == KEY_ARROW_DOWN) {
        buffer.moveDown();
        return ModeAction::NONE;
    }
    // zwykle znaki ASCII
    if (key >= 32 && key <= 126) {
        buffer.insertChar(static_cast<char>(key));
    }

    return ModeAction::NONE;
}

std::string InsertMode::getStatusBarText() const {
    return "-- INSERT --";
}