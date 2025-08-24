#include "../../include/command.h"

class Rot : public Command {
    void execute(Context& context) override {
        if(context.stack.size() < 3) {
            context.stack.clear();
            throw std::runtime_error("stack underflow");
        }
        int temp = context.stack[context.stack.size() - 1];
        context.stack[context.stack.size() - 1] = context.stack[context.stack.size() - 2];
        context.stack[context.stack.size() - 2] = context.stack[context.stack.size() - 3];
        context.stack[context.stack.size() - 3] = temp;
    }
};

Command* createRot() {
    return new Rot;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("rot", createRot);
}