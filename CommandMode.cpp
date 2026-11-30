#include "CommandMode.h"

CommandMode::CommandMode()
    : EditorMode("COMMAND"), prefix(':'), input(""), lastMessage("") {}

void CommandMode::start(char commandPrefix) {
    prefix = commandPrefix;
    input.clear();
    lastMessage.clear();
}

std::string CommandMode::getLastMessage() const {
    return lastMessage;
}

void CommandMode::clearLastMessage() {
    lastMessage.clear();
}

ModeAction CommandMode::handleKey(int key, TextBuffer& buffer) {
    if (key == KEY_ESC) {
        input.clear();
        return ModeAction::SWITCH_TO_NORMAL;
    }

    if (key == KEY_BACKSPACE_KEY || key == 8) {
        if (!input.empty()) {
            input.pop_back();
            return ModeAction::NONE;
        }
        return ModeAction::SWITCH_TO_NORMAL;
    }

    if (key == KEY_ENTER_KEY || key == '\r') {
        std::string cmd = input;
        input.clear();

        if (prefix == ':') {
            if (cmd == "w") {
                if (buffer.saveToFile()) {
                    lastMessage = "Zapisano plik: " + buffer.getFilename();
                } else {
                    lastMessage = "Blad zapisu pliku";
                }
                return ModeAction::SWITCH_TO_NORMAL;
            }
            if (cmd == "q") {
                return ModeAction::QUIT;
            }
            if (cmd == "wq") {
                if (buffer.saveToFile()) {
                    return ModeAction::QUIT;
                }
                lastMessage = "Blad zapisu pliku";
                return ModeAction::SWITCH_TO_NORMAL;
            }
            lastMessage = "Nieznana komenda: :" + cmd;
            return ModeAction::SWITCH_TO_NORMAL;
        }

        if (prefix == '/') {
            int row = 0;
            int col = 0;
            if (buffer.findText(cmd, row, col)) {
                buffer.setCursor(row, col);
                lastMessage = "Znaleziono: " + cmd;
            } else {
                lastMessage = "Nie znaleziono: " + cmd;
            }
            return ModeAction::SWITCH_TO_NORMAL;
        }
    }

    if (key >= 32 && key <= 126) {
        input.push_back(static_cast<char>(key));
    }

    return ModeAction::NONE;
}

std::string CommandMode::getStatusBarText() const {
    return std::string(1, prefix) + input;
}