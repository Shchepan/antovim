#ifndef NORMALMODE_H
#define NORMALMODE_H

#include "EditorMode.h"

class NormalMode : public EditorMode {
public:
    NormalMode();

    ModeAction handleKey(int key, TextBuffer& buffer) override;
    std::string getStatusBarText() const override;
};

#endif