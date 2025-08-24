#include "../include/forth.h"

#include <string>
#include <memory>

Forth::Forth(std::istream& stream) : stream_(stream) {
	run();
}

void Forth::run() {
	while(true) {
		Interface interface;
		if(typeid(stream_) == typeid(std::cin))
			interface.printInputReady();
		if(!parse()) break;
		if(typeid(stream_) == typeid(std::cin))
			interface.printAcceptance();
		interpret();
		if(typeid(stream_) == typeid(std::cin))
			interface.printStack(stack_);
	}
}

void Forth::interpret() {
	Interface interface;
	for(size_t i = 0; i < string_.size(); ++i) {
		if(std::isdigit(string_[i].data()[0]) || std::isdigit(string_[i].data()[1])) {
			stack_.push_back(std::atoi(string_[i].data()));
			continue;
		}
		
		Context context = { i, stack_, string_ };
		std::unique_ptr<Command> cmdPtr;
		try {
			cmdPtr = Factory<std::string, Command>::getInstance()->createCommand(string_[i]);
		} catch(const std::exception& error) {
			interface.printMessage("Error: invalid syntax");
			break;
		}
		try {
			cmdPtr->execute(context);
		} catch(const std::exception& error) {
			interface.printError(error);
			break;
		}
	}
	if(interface.isAnyPrintCommands()) {
		interface.printNextLine();
	}
	string_.clear();
}

bool Forth::parse() {
	std::string buffer;
	if(!std::getline(stream_, buffer)) return false;
	
	if(buffer[buffer.size() - 1] == ' ')
		buffer.erase(buffer.size() - 1);
	size_t bufferIndex = 0;
	for(size_t i = 0; i <= buffer.length(); ++i) {
		if(buffer[i] != ' ' && buffer[i] != '\0')
			continue;

		std::string word;
		for(size_t k = 0; k < i - bufferIndex; ++k)
			word += buffer[k + bufferIndex];
		bufferIndex += word.length() + 1;
		
		string_.push_back(word);
	}

	return true;
}

void Forth::fileParse() {
	return;
}