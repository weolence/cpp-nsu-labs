#include "../../include/command.h"

namespace {
    constexpr char quotation = 39;
}

class Print : public Command {
    virtual void execute(Context& context) override {
        bool quotationFlag = false;
        size_t quotationIndex = 0;
        for(size_t i = context.programIndex + 1; i < context.program.size(); ++i) {
            if(context.program[i][context.program[i].length() - 1] == quotation) {
                quotationFlag = true;
                quotationIndex = i;
                break;
            }
        }
        if(!quotationFlag) 
            throw std::runtime_error("invalid syntax");

        context.program[quotationIndex].pop_back();

        Interface interface;
        for(size_t i = context.programIndex + 1; i <= quotationIndex; ++i) {
            interface.printMessage(context.program[i]);
        }

        context.programIndex = quotationIndex;
    }
};

Command* createPrint() {
    return new Print;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator(".'", createPrint);
}
