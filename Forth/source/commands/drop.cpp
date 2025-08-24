#include "../../include/command.h"

class Drop : public Command {
    void execute(Context& context) override {
        if(!context.stack.size()) throw std::runtime_error("stack underflow");
        context.stack.pop_back();
    }
};

Command* createDrop() {
    return new Drop;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("drop", createDrop);
}