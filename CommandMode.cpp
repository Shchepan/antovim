#include "CommandMode.h"

CommandMode::CommandMode()
    : EditorMode("COMMAND"), prefix(':'), input("") {}

void CommandMode::start(char commandPrefix) {
    prefix = commandPrefix;
    input.clear();
}

ModeAction CommandMode::executeCommand(const std::string& cmd, const TextBuffer& buffer) const {
    if (cmd == "w") {
        buffer.saveToFile();
    } else if (cmd == "q") {
        return ModeAction::QUIT;
    }
    return ModeAction::NORMAL;
}

void CommandMode::executeSearch(const std::string& query, TextBuffer& buffer) const {
    int row = 0;
    int col = 0;
    if (buffer.findText(query, row, col)) {
        buffer.setCursor(row, col);
    }
}

ModeAction CommandMode::handleKey(int key, TextBuffer& buffer) {
    if (key == 27) { // Esc
        input.clear();
        return ModeAction::NORMAL;
    }

    if (key == 127 || key == 8) { // Backspace
        if (!input.empty()) {
            input.pop_back();
            return ModeAction::NONE;
        }
        return ModeAction::NORMAL;
    }

    if (key == '\n' || key == '\r') { // Enter
        std::string cmd = input;
        input.clear();

        if (prefix == ':') {
            return executeCommand(cmd, buffer);
        }
        executeSearch(cmd, buffer);
        return ModeAction::NORMAL;
    }

    if (key >= 32 && key <= 126) {
        input.push_back(static_cast<char>(key));
    }

    return ModeAction::NONE;
}

std::string CommandMode::getStatusBarText() const {
    return std::string(1, prefix) + input;
}