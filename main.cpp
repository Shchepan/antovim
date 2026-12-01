#include "AntoVim.h"

int main(int argc, char* argv[]) {
    if (argc > 1) {
        AntoVim editor(argv[1]);
        editor.run();
    } else {
        AntoVim editor;
        editor.run();
    }

    return 0;
}