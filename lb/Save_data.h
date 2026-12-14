#ifndef SAVE_DATA_H_
#define SAVE_DATA_H_

#include <string>
#include <vector>
#include <map>
#include "console_input_reader.h"

class SaveData {
public:
	unsigned int seed = 0;
	int mode = 1;
	std::vector<std::string> layouts;
	std::vector<std::string> inputs;
	std::map<char, ConsoleInputReader::Command> keys;
};

#endif
