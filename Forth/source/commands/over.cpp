#include "../../include/command.h"

class Over : public Command {
    void execute(Context& context) override {
        if(context.stack.size() < 2) {
            context.stack.pop_back();
            throw std::runtime_error("stack underflow");
        }
        context.stack.push_back(context.stack[context.stack.size() - 2]);
    }
};

Command* createOver() {
    return new Over;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("over", createOver);
}