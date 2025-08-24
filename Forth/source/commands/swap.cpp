#include "../../include/command.h"

class Swap : public Command {
    void execute(Context& context) override {
        if(context.stack.size() < 2) {
            context.stack.pop_back();
            throw std::runtime_error("stack underflow");
        }
        std::swap(context.stack[context.stack.size() - 1], context.stack[context.stack.size() - 2]);
    }
};

Command* createSwap() {
    return new Swap;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("swap", createSwap);
}