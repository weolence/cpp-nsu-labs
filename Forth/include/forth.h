#pragma once

#include <fstream>
#include <vector>

#include "command.h"
#include "factory.h"
#include "interface.h"

class Forth {
public:
	Forth(std::istream& stream);
	Forth() = delete;
	Forth(const Forth& other) = delete;
	Forth(Forth&& other) = delete;
	~Forth() = default;

	Forth& operator=(const Forth& other) = delete;
	Forth& operator=(Forth&& other) = delete;
private:
	std::vector<int> stack_;
	std::vector<std::string> string_;
	std::istream& stream_;
	
	void fileParse(); // Takes string from stream_ and turns it into vector of tokens(string)
	void interpret(); // Takes string of words, which is prepared for intrepreting
	bool parse(); // Litteraly takes a string from cin/file depends on state and converts it to the string of words
	void run(); // runs forth cycle
};
