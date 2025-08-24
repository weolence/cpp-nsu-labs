#include "../include/interface.h"

bool Interface::anyPrintCommands = false;

bool Interface::isAnyPrintCommands() {
    return anyPrintCommands;
}

void Interface::printAcceptance() {
    std::cout << "< ok" << std::endl;
}

void Interface::printASCII(const int& number) {
    std::cout << (char)number << " ";
    anyPrintCommands = true;
}

void Interface::printError(const std::exception& error) {
    std::cout << "Error: " << error.what() << std::endl;
}

void Interface::printInputReady() {
    std::cout << "> ";
}

void Interface::printMessage(std::string message) {
    std::cout << message << " ";
    anyPrintCommands = true;
}

void Interface::printNextLine() {
    std::cout << '\n';
    anyPrintCommands = false;
}

void Interface::printStack(const std::vector<int>& stack) {
    for(size_t i = 0; i < stack.size(); ++i) {
        std::cout << stack[i] << " ";
    }
    std::cout << "<- Top" << std::endl;
}

void Interface::printStackTop(const std::vector<int>& stack) {
    if(!stack.size()) throw std::runtime_error("Stack underflow");
    std::cout << stack[stack.size() - 1] << " ";
    anyPrintCommands = true;
}
