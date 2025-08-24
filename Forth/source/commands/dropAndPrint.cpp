#include "../../include/command.h"

class DropAndPrint : public Command {
    void execute(Context& context) override {
        if(!context.stack.size()) throw std::runtime_error("stack underflow");
        Interface interface;
        interface.printStackTop(context.stack);
        context.stack.pop_back();
    }
};

Command* createDropAndPrint() {
    return new DropAndPrint;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator(".", createDropAndPrint);
}