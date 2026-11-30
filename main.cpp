#include <iostream>
#include <vector>
#include "TextBuffer.h"
#include "EditorMode.h"
#include "NormalMode.h"
#include "InsertMode.h"
#include "CommandMode.h"

int main() {
    TextBuffer buffer;
    NormalMode normalMode;
    InsertMode insertMode;
    CommandMode commandMode;

    EditorMode* currentMode = &normalMode;

    // prosty test wpisywania, usuwania linii i wyszukiwania
    std::vector<int> demoKeys = {
        'i', 'H', 'e', 'l', 'l', 'o', ' ', 'A', 'n', 't', 'o', 'V', 'i', 'm',
        KEY_ENTER_KEY, 'D', 'o', ' ', 'u', 's', 'u', 'n', 'i', 'e', 'c', 'i', 'a',
        KEY_ESC,
        'd', 'd',
        '/', 'A', 'n', 't', 'o', KEY_ENTER_KEY
    };

    for (int key : demoKeys) {
        ModeAction action = currentMode->handleKey(key, buffer);
        if (action == ModeAction::SWITCH_TO_INSERT) {
            currentMode = &insertMode;
        } else if (action == ModeAction::SWITCH_TO_NORMAL) {
            currentMode = &normalMode;
        } else if (action == ModeAction::SWITCH_TO_COMMAND_COLON) {
            commandMode.start(':');
            currentMode = &commandMode;
        } else if (action == ModeAction::SWITCH_TO_COMMAND_SEARCH) {
            commandMode.start('/');
            currentMode = &commandMode;
        }
    }

    std::cout << "Tryb: " << currentMode->getStatusBarText() << "\n";
    std::cout << "Komunikat: " << commandMode.getLastMessage() << "\n";
    std::cout << "Kursor: " << (buffer.getCursorRow() + 1)
              << ":" << (buffer.getCursorCol() + 1) << "\n";

    for (int i = 0; i < buffer.getLineCount(); ++i) {
        std::cout << buffer.getLine(i) << "\n";
    }

    return 0;
}