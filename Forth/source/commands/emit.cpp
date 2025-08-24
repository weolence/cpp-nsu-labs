#include "../../include/command.h"

class Emit : public Command {
    void execute(Context& context) override {
        if(!context.stack.size()) throw std::runtime_error("stack underflow");
        Interface interface;
        interface.printASCII(context.stack[context.stack.size() - 1]);
        context.stack.pop_back();
    }
};

Command* createEmit() {
    return new Emit;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("emit", createEmit);
}