#include "console_input_reader.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <fstream>
#include <set>

const std::map<ConsoleInputReader::Command, std::pair<char, std::string>>
ConsoleInputReader::kCommandInfo = {
	{ Command::kMoveUp, { 'w', "up" } },
	{ Command::kMoveDown, { 's', "down" } },
	{ Command::kMoveLeft, { 'a', "left" } },
	{ Command::kMoveRight, { 'd', "right" } },
	{ Command::kUseAbility, { 'u', "ability" } },
	{ Command::kSwitchView, { 'v', "view" } },
	{ Command::kEndTurn, { 'e', "end" } },
	{ Command::kExit, { 'q', "menu" } },
	{ Command::kSave, { 'p', "save" } },
	{ Command::kLoad, { 'l', "load" } }
};

ConsoleInputReader::ConsoleInputReader(std::istream& input, std::ostream& output)
	: input_(input), output_(output) {
	ResetKeys();
}

void ConsoleInputReader::ResetKeys() {
	keys_.clear();
	for (const auto& entry : kCommandInfo) {
		keys_.emplace(entry.second.first, entry.first);
	}
}

ConsoleInputReader::Command ConsoleInputReader::ReadCommand() {
	while (true) {
		reading_command_ = true;
		std::string prompt = "Command (";
		for (const auto& entry : keys_) {
			prompt += std::string(1, entry.first) + "=" + kCommandInfo.at(entry.second).second + " ";
		}
		const auto command = ReadParsedValue<Command>(prompt + "): ", "Unknown command.",
			[this](const std::string& line) { return ParseCommand(line); }).value_or(Command::kExit);
		reading_command_ = false;
		if (!command_hook_ || !command_hook_(command)) {
			return command;
		}
	}
}

std::optional<int> ConsoleInputReader::ReadNumber(const std::string& prompt, int minimum,
	int maximum) {
	return ReadParsedValue<int>(prompt, "Invalid choice.",
		[this, minimum, maximum](const std::string& inputLine) -> std::optional<int> {
			const std::optional<int> number = ParseNumber(inputLine);
			if (number.has_value() && *number >= minimum && *number <= maximum) {
				return number;
			}
			return std::nullopt;
		});
}

std::optional<Position> ConsoleInputReader::ReadPosition(const std::string& prompt) {
	// The parsed value is itself optional: an empty line is a valid answer that means "cancel".
	using PositionOrCancel = std::optional<Position>;
	return ReadParsedValue<PositionOrCancel>(prompt, "Type the position as: row column.",
		[this](const std::string& inputLine) -> std::optional<PositionOrCancel> {
			if (inputLine.find_first_not_of(" \t") == std::string::npos) {
				return PositionOrCancel(std::nullopt);
			}
			const std::optional<Position> position = ParsePosition(inputLine);
			if (!position.has_value()) {
				return std::nullopt;
			}
			return PositionOrCancel(position);
		}).value_or(std::nullopt);
}

template <typename Value>
std::optional<Value> ConsoleInputReader::ReadParsedValue(const std::string& prompt,
	const std::string& errorMessage,
	const std::function<std::optional<Value>(const std::string&)>& parse) {
	std::string inputLine;
	while (true) {
		if (reading_command_ && replay_boundary_) {
			replay_boundary_();
		}
		output_ << prompt;
		if (!(line_source_ ? line_source_(inputLine, reading_command_) : static_cast<bool>(std::getline(input_,
			inputLine)))) {
			return std::nullopt;
		}
		const std::optional<Value> value = parse(inputLine);
		if (value.has_value()) {
			return value;
		}
		output_ << errorMessage << '\n';
	}
}

std::optional<ConsoleInputReader::Command> ConsoleInputReader::ParseCommand(
	const std::string& inputLine) const {
	if (inputLine.empty()) {
		return std::nullopt;
	}
	const char key = static_cast<char>(std::tolower(static_cast<unsigned char>(inputLine.front())));
	const auto commandIterator = keys_.find(key);
	if (commandIterator == keys_.end()) {
		return std::nullopt;
	}
	return commandIterator->second;
}

std::optional<int> ConsoleInputReader::ParseNumber(const std::string& inputLine) const {
	std::istringstream lineStream(inputLine);
	int number = 0;
	if (!(lineStream >> number) || HasExtraText(lineStream)) {
		return std::nullopt;
	}
	return number;
}

std::optional<Position> ConsoleInputReader::ParsePosition(const std::string& inputLine) const {
	std::string normalizedLine = inputLine;
	std::replace_if(normalizedLine.begin(), normalizedLine.end(),
		[](char symbol) { return symbol == '(' || symbol == ')' || symbol == ','; }, ' ');
	std::istringstream lineStream(normalizedLine);
	int row = 0;
	int column = 0;
	if (!(lineStream >> row >> column) || HasExtraText(lineStream)) {
		return std::nullopt;
	}
	return Position(row, column);
}

bool ConsoleInputReader::HasExtraText(std::istream& lineStream) const {
	std::string extraText;
	return static_cast<bool>(lineStream >> extraText);
}

bool ConsoleInputReader::IsValidKey(int key) {
	return key >= 33 && key <= 126 && !(key >= 'A' && key <= 'Z');
}

bool ConsoleInputReader::SetKeys(const std::map<char, Command>& keys) {
	std::set<Command> assigned;
	for (const auto& entry : keys) {
		if (!IsValidKey(static_cast<unsigned char>(entry.first)) ||
			entry.second < Command::kMoveUp || entry.second >= Command::kCount ||
			!assigned.insert(entry.second).second) {
			return false;
		}
	}
	if (assigned.size() == static_cast<std::size_t>(Command::kCount)) {
		keys_ = keys;
		return true;
	}
	return false;
}

void ConsoleInputReader::SetLineSource(std::function<bool(std::string&, bool)> source) {
	line_source_ = std::move(source);
}

void ConsoleInputReader::SetCommandHook(std::function<bool(Command)> hook) {
	command_hook_ = std::move(hook);
}

bool ConsoleInputReader::LoadKeys(const std::string& path) {
	std::ifstream file(path);
	std::map<std::string, Command> names;
	for (const auto& entry : kCommandInfo) {
		names.emplace(entry.second.second, entry.first);
	}
	std::map<char, Command> candidate;
	std::set<Command> assigned;
	std::string line, name, key, extra;
	while (std::getline(file, line)) {
		std::istringstream parser(line);
		if (!(parser >> name)) {
			continue;
		}
		if (!(parser >> key) || parser >> extra || key.size() != 1 || static_cast<unsigned char>(key[0]) < 33
			|| static_cast<unsigned char>(key[0]) > 126 || !names.count(name)) {
			ResetKeys();
			return false;
		}
		char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key[0])));
		if (!candidate.emplace(normalized, names.at(name)).second || !assigned.insert(names.at(name)).second) {
			ResetKeys();
			return false;
		}
	}
	if (assigned.size() != names.size()) {
		ResetKeys();
		return false;
	}
	if (!SetKeys(candidate)) {
		ResetKeys();
		return false;
	}
	return true;
}
