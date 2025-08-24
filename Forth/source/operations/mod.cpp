#include "../../include/command.h"

class Mod : public Command {
    void execute(Context& context) override {
        if(context.stack.size() < 2) {
            context.stack.pop_back();
            throw std::runtime_error("stack underflow");
        }

        int argR = context.stack[context.stack.size() - 1];
        context.stack.pop_back();

        int argL = context.stack[context.stack.size() - 1];
        context.stack.pop_back();

        if(!argR) throw std::runtime_error("dividing by zero");
        
        context.stack.push_back(argL % argR);
    }
};

Command* createMod() {
    return new Mod;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("mod", createMod);
}