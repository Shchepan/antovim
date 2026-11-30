#include "NormalMode.h"

NormalMode::NormalMode()
    : EditorMode("NORMAL"), waitingForSecondD(false) {}

ModeAction NormalMode::handleKey(int key, TextBuffer& buffer) {
    // obsluga dd do usuwania linii
    if (waitingForSecondD) {
        waitingForSecondD = false;
        if (key == 'd') {
            buffer.deleteLine();
        }
        return ModeAction::NONE;
    }

    switch (key) {
        case 'h':
        case KEY_ARROW_LEFT:
            buffer.moveLeft();
            break;
        case 'l':
        case KEY_ARROW_RIGHT:
            buffer.moveRight();
            break;
        case 'k':
        case KEY_ARROW_UP:
            buffer.moveUp();
            break;
        case 'j':
        case KEY_ARROW_DOWN:
            buffer.moveDown();
            break;
        case 'x':
            buffer.deleteChar();
            break;
        case 'd':
            waitingForSecondD = true;
            break;
        case 'i':
            return ModeAction::SWITCH_TO_INSERT;
        case 'a':
            buffer.moveRight();
            return ModeAction::SWITCH_TO_INSERT;
        case ':':
            return ModeAction::SWITCH_TO_COMMAND_COLON;
        case '/':
            return ModeAction::SWITCH_TO_COMMAND_SEARCH;
        default:
            break;
    }

    return ModeAction::NONE;
}

std::string NormalMode::getStatusBarText() const {
    if (waitingForSecondD) {
        return "-- NORMAL -- (d...)";
    }
    return "-- NORMAL --";
}