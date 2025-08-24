#include "../../include/command.h"

// DO PART
class Do : public Command {
    virtual void execute(Context& context) override {
        if(context.stack.size() < 2) {
            context.stack.clear();
            throw std::runtime_error("stack underflow");
        }
        if(context.stack[context.stack.size() - 1] > context.stack[context.stack.size() - 2]) {
            context.stack.pop_back();
            context.stack.pop_back();
            throw std::runtime_error("invalid borders");
        }

        //creating a counter of iterations
        context.program.push_back(std::to_string(context.stack[context.stack.size() - 1]));
        //moving begin num to the end of program
        context.program.push_back(std::to_string(context.stack[context.stack.size() - 1]));
        context.stack.pop_back();
        //moving limit num to the end of program
        context.program.push_back(std::to_string(context.stack[context.stack.size() - 1]));
        context.stack.pop_back();
        //moving do index to the end of program
        context.program.push_back(std::to_string(context.programIndex));
        //creating an index for places of i
        context.program.push_back("");
        /*
        program looks like: .... [i] [beginIndex] [limitIndex] [doIndex] [indexes of i]
        */
        
        size_t depth = 1;
        size_t loopIndex = 0;
        for(size_t i = context.programIndex + 1; depth && i < context.program.size(); ++i) {
            if(context.program[i] == "do") ++depth;
            else if(context.program[i] == "loop") {
                --depth;
                loopIndex = i;
            }
        }

        context.programIndex = loopIndex - 1;
    }
};

Command* createDo() {
    return new Do;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("do", createDo);
}

// LOOP PART
namespace {
    constexpr size_t doRequirement = 5;
}

class Loop : public Command {
    virtual void execute(Context& context) override {
        if(context.program[context.programIndex + 1] != ";")
            throw std::runtime_error("invalid syntax");
        if(std::stoi(context.program[context.program.size() - 5]) == std::stoi(context.program[context.program.size() - 4])) {
            size_t depth = 1;
            for(int i = context.programIndex - 1; depth && i >= 0; --i) {
                if(context.program[i] == "loop") ++depth;
                else if(context.program[i] == "do") --depth;
            }
            if(depth) throw std::runtime_error("invalid syntax");
        }
        if(std::stoi(context.program[context.program.size() - 5]) == std::stoi(context.program[context.program.size() - 3])) {
            context.program.erase(context.program.end() - doRequirement, context.program.end());
            context.programIndex++;
            return;
        }

        if(std::stoi(context.program[context.program.size() - 5]) == std::stoi(context.program[context.program.size() - 4])) {
            size_t depth = 1;
            for(size_t i = std::stoi(context.program[context.program.size() - 2]) + 1; depth && i < context.program.size(); ++i) {
                if(context.program[i] == "do") ++depth;
                else if(context.program[i] == "loop") --depth;
                if(context.program[i] == "i" && depth == 1) context.program[context.program.size() - 1] += (std::to_string(i) + " ");
            }
        }

        std::vector<size_t> indexes;
        std::string num;
        for(char i : context.program[context.program.size() - 1]) {
            if(i != ' ') {
                num += i;
                continue;
            }
            indexes.push_back(std::stoi(num));
            num.clear();
        }
        for(size_t i : indexes) {
            context.program[i] = context.program[context.program.size() - 5];
        }

        context.programIndex = std::stoi(context.program[context.program.size() - 2]);
        int temp = std::stoi(context.program[context.program.size() - 5]);
        temp++;
        context.program[context.program.size() - 5] = std::to_string(temp);
    }
};

Command* createLoop() {
    return new Loop;
}

namespace {
    bool b = Factory<std::string, Command>::getInstance()->registerCreator("loop", createLoop);
}
