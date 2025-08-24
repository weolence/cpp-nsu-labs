#include "../../include/command.h"

class Cr : public Command {
    void execute(Context& context) override {
        std::cout << std::endl;
    }
};

Command* createCr() {
    return new Cr;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("cr", createCr);
}