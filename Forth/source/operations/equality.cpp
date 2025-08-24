#include "../../include/command.h"

class Equality : public Command {
    void execute(Context& context) override {
        if(context.stack.size() < 2) {
            context.stack.pop_back();
            throw std::runtime_error("stack underflow");
        }

        int argR = context.stack[context.stack.size() - 1];
        context.stack.pop_back();

        int argL = context.stack[context.stack.size() - 1];
        context.stack.pop_back();
        
        context.stack.push_back(argL == argR);
    }
};

Command* createEquality() {
    return new Equality;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("=", createEquality);
}