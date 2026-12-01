#ifndef COMMANDMODE_H
#define COMMANDMODE_H

#include <string>
#include "EditorMode.h"

class CommandMode : public EditorMode {
private:
    char prefix;
    std::string input;

    ModeAction executeCommand(const std::string& cmd, const TextBuffer& buffer) const;
    void executeSearch(const std::string& query, TextBuffer& buffer) const;

public:
    CommandMode();

    void start(char commandPrefix);

    ModeAction handleKey(int key, TextBuffer& buffer) override;
    std::string getStatusBarText() const override;
};

#endif