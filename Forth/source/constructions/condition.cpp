#include "../../include/command.h"

/* 
MAIN CONCEPT:
[0] [IF] [2] [ELSE] [THEN] [;] ....
  pI was here
then we look at the top of stack and move pI straight to index of 
*/

// IF PART
class Condition : public Command {
    virtual void execute(Context& context) override {
        size_t depth = 1;
        size_t ifIndex = context.programIndex;
        size_t elseIndex = 0;
        size_t thenIndex = 0;

        for(size_t i = context.programIndex + 1; depth && i < context.program.size(); ++i) {
            if(context.program[i] == "if") ++depth;
            else if(context.program[i] == "then") {
                --depth;
                thenIndex = i;
            }
            if(depth == 1 && context.program[i] == "else")
                elseIndex = i;
        }

        if(depth) throw std::runtime_error("invalid syntax");
        if(!thenIndex || thenIndex + 1 > context.program.size() || context.program[thenIndex + 1] != ";") {
            context.stack.pop_back();
            throw std::runtime_error("invalid syntax");
        }
        if(!context.stack.size())
            throw std::runtime_error("stack underflow");
        
        if(!context.stack[context.stack.size() - 1]) {
            elseIndex?context.programIndex = elseIndex : (thenIndex - 1);
            context.stack.pop_back();
            return;
        }

        context.stack.pop_back();
    }
};

Command* createCondition() {
    return new Condition;
}

namespace {
    bool a = Factory<std::string, Command>::getInstance()->registerCreator("if", createCondition);
}

// ELSE PART
class Else : public Command {
    virtual void execute(Context& context) override {
        /*
        Program look:
        .... if .... else ..... then ; .....
        we need to chech that there are if on left and then on right for every else
        */
        size_t thenIndex = 0;
        size_t depth = 1;
        for(size_t i = context.programIndex + 1; depth && i < context.program.size(); ++i) {
            if(context.program[i] == "if") ++depth;
            else if(context.program[i] == "then") {
                --depth;
                thenIndex = i;
            }
        }
        if(depth) throw std::runtime_error("invalid syntax");
        depth = 1;
        for(size_t i = context.programIndex - 1; depth && i < context.program.size(); --i) {
            if(context.program[i] == "then") ++depth;
            else if(context.program[i] == "if") --depth;
        }
        if(depth) throw std::runtime_error("invalid syntax");

        if(!thenIndex || thenIndex + 1 > context.program.size() || context.program[thenIndex + 1] != ";") {
            throw std::runtime_error("invalid syntax");
        }

        context.programIndex = thenIndex - 1;
    }
};

Command* createElse() {
    return new Else;
}

namespace {
    bool b = Factory<std::string, Command>::getInstance()->registerCreator("else", createElse);
}

// THEN PART
class Then : public Command {
    virtual void execute(Context& context) override {
        size_t depth = 1;
        for(size_t i = context.programIndex - 1; depth && i < context.program.size(); --i) {
            if(context.program[i] == "then") ++depth;
            else if(context.program[i] == "if") --depth;
        }
        if(depth || context.programIndex + 1 > context.program.size() || context.program[context.programIndex + 1] != ";") 
            throw std::runtime_error("invalid syntax");
        context.programIndex++;
    }
};

Command* createThen() {
    return new Then;
}

namespace {
    bool c = Factory<std::string, Command>::getInstance()->registerCreator("then", createThen);
}