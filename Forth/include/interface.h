#pragma once
#include <iostream>
#include <vector>

class Interface {
public:
    Interface() = default;
    Interface(const Interface& other) = delete;
    Interface(Interface&& other) = delete;
    ~Interface() = default;

    Interface& operator=(const Interface& other) = delete;
    Interface& operator=(Interface&& other) = delete;

    bool isAnyPrintCommands();
    void printAcceptance();
    void printASCII(const int& number);
    void printError(const std::exception& error);
    void printInputReady();
    void printMessage(std::string message);
    void printNextLine();
    void printStack(const std::vector<int>& stack);
    void printStackTop(const std::vector<int>& stack);
private:
    static bool anyPrintCommands; //Needed for checking if any stack elements were printed
    /*
    Example:
    > 3                             > 3 4
    < ok '\n'                       < ok '\n'
    > .                             > . . 
    < ok '\n'                       < ok '\n'
    3 '\n' from anyPrintCommands    3 4 '\n' - only one symbol because of anyPrintCommands
    <- Top                          <- Top
    So we cant do '\n' after any operation because of examples like that and needed output like 3 4 in case of '.' operand
    */
};
