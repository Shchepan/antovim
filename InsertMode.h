#ifndef INSERTMODE_H
#define INSERTMODE_H

#include "EditorMode.h"

class InsertMode : public EditorMode {
public:
    InsertMode();

    ModeAction handleKey(int key, TextBuffer& buffer) override;
    std::string getStatusBarText() const override;
};

#endif