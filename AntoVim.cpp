#include "AntoVim.h"
#include <ncurses.h>

AntoVim::AntoVim()
    : buffer(), currentMode(&normalMode), running(true) {
    initScreen();
}

AntoVim::AntoVim(const std::string& filename)
    : buffer(filename), currentMode(&normalMode), running(true) {
    initScreen();
}

AntoVim::~AntoVim() {
    // wraca do zwyklego terminala po wyjsciu
    endwin();
}

void AntoVim::initScreen() {
    initscr();
    cbreak();
    noecho();
    set_escdelay(25);
}

void AntoVim::draw() const {
    erase();

    int rows = 0;
    int cols = 0;
    getmaxyx(stdscr, rows, cols);

    if (rows < 2 || cols < 1) {
        refresh();
        return;
    }

    int maxLines = rows - 1;
    for (int i = 0; i < buffer.getLineCount() && i < maxLines; ++i) {
        std::string line = buffer.getLine(i);
        mvaddnstr(i, 0, line.c_str(), cols);
    }

    // pasek statusu na samym dole okna
    std::string status = currentMode->getStatusBarText()
        + " | " + buffer.getFilename()
        + " | " + std::to_string(buffer.getCursorRow() + 1)
        + ":" + std::to_string(buffer.getCursorCol() + 1);

    attron(A_REVERSE);
    mvhline(rows - 1, 0, ' ', cols);
    mvaddnstr(rows - 1, 0, status.c_str(), cols);
    attroff(A_REVERSE);

    int y = buffer.getCursorRow();
    int x = buffer.getCursorCol();
    if (y >= maxLines) {
        y = maxLines - 1;
    }
    if (x >= cols) {
        x = cols - 1;
    }
    move(y, x);

    refresh();
}

void AntoVim::handleAction(ModeAction action) {
    switch (action) {
        case ModeAction::NORMAL:
            currentMode = &normalMode;
            break;
        case ModeAction::INSERT:
            currentMode = &insertMode;
            break;
        case ModeAction::COLON:
            commandMode.start(':');
            currentMode = &commandMode;
            break;
        case ModeAction::SEARCH:
            commandMode.start('/');
            currentMode = &commandMode;
            break;
        case ModeAction::QUIT:
            running = false;
            break;
        case ModeAction::NONE:
            break;
    }
}

void AntoVim::run() {
    while (running) {
        draw();
        int key = getch();
        ModeAction action = currentMode->handleKey(key, buffer);
        handleAction(action);
    }
}