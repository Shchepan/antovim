#ifndef COMMANDMODE_H
#define COMMANDMODE_H

#include <string>
#include "EditorMode.h"

class CommandMode : public EditorMode {
private:
    char prefix;
    std::string input;
    std::string lastMessage;

public:
    CommandMode();

    void start(char commandPrefix);
    std::string getLastMessage() const;
    void clearLastMessage();

    ModeAction handleKey(int key, TextBuffer& buffer) override;
    std::string getStatusBarText() const override;
};

#endif