#include <fstream>

#include "../include/forth.h"

int main() {
	std::fstream streamFile("../program.txt");
	Forth forth(std::cin);
	return 0;
}