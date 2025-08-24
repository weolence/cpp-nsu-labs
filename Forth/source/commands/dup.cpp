#include "../../include/command.h"

class Dup : public Command {
    void execute(Context& context) override {
        if(!context.stack.size()) throw std::runtime_error("stack underflow");
        context.stack.push_back(context.stack[context.stack.size() - 1]);
    }
};

Command* createDup() {
    return new Dup;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("dup", createDup);
}