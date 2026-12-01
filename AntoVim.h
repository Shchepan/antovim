#ifndef ANTOVIM_H
#define ANTOVIM_H

#include <string>
#include "TextBuffer.h"
#include "EditorMode.h"
#include "NormalMode.h"
#include "InsertMode.h"
#include "CommandMode.h"

class AntoVim {
private:
    TextBuffer buffer;
    NormalMode normalMode;
    InsertMode insertMode;
    CommandMode commandMode;
    EditorMode* currentMode;
    bool running;

    void initScreen();
    void draw() const;
    void handleAction(ModeAction action);

public:
    AntoVim();
    AntoVim(const std::string& filename);
    ~AntoVim();

    void run();
};

#endif