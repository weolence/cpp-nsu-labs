#pragma once
#include <stdexcept>
#include <vector>

#include "factory.h"
#include "interface.h"

struct Context {
	size_t& programIndex;
	std::vector<int>& stack;
	std::vector<std::string>& program;
};

class Command {
public:
    virtual void execute(Context& context) = 0;
};