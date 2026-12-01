#include "NormalMode.h"

NormalMode::NormalMode() : EditorMode("NORMAL") {}

ModeAction NormalMode::handleKey(int key, TextBuffer& buffer) {
    switch (key) {
        case 'h':
            buffer.moveLeft();
            break;
        case 'l':
            buffer.moveRight();
            break;
        case 'k':
            buffer.moveUp();
            break;
        case 'j':
            buffer.moveDown();
            break;
        case 'd':
            buffer.deleteLine();
            break;
        case 'i':
            return ModeAction::INSERT;
        case ':':
            return ModeAction::COLON;
        case '/':
            return ModeAction::SEARCH;
        default:
            break;
    }

    return ModeAction::NONE;
}

std::string NormalMode::getStatusBarText() const {
    return "-- " + getName() + " --";
}