#ifndef CONSOLE_INPUT_READER_H_
#define CONSOLE_INPUT_READER_H_

#include <functional>
#include <utility>
#include <istream>
#include <map>
#include <optional>
#include <ostream>
#include <string>

#include "position.h"

class ConsoleInputReader {
public:
	enum class Command {
		kMoveUp,
		kMoveDown,
		kMoveLeft,
		kMoveRight,
		kUseAbility,
		kSwitchView,
		kEndTurn,
		kExit,
		kSave,
		kLoad,
		kCount
	};

	ConsoleInputReader(std::istream& input, std::ostream& output);
	const std::map<char, Command>& GetKeys() const {
		return keys_;
	}
	bool SetKeys(const std::map<char, Command>& keys);
	void SetLineSource(std::function<bool(std::string&, bool)> source);
	void SetCommandHook(std::function<bool(Command)> hook);
	bool LoadKeys(const std::string& path);
	static bool IsValidKey(int key);
	void SetReplayBoundary(std::function<void()> callback) {
		replay_boundary_ = std::move(callback);
	}

	// Returns kExit when the input ends.
	Command ReadCommand();
	// Asks until a number in [minimum, maximum] is typed. Returns std::nullopt when the input ends.
	std::optional<int> ReadNumber(const std::string& prompt, int minimum, int maximum);
	// Asks until a position is typed (as "row column", "row, column" or "(row, column)").
	// Returns std::nullopt if an empty line is typed (cancel) or the input ends.
	std::optional<Position> ReadPosition(const std::string& prompt);

private:


	// To add a command, add an enum value, one line to this table and a handler in the controller.
	static const std::map<Command, std::pair<char, std::string>> kCommandInfo;
	void ResetKeys();

	// Asks until the line can be parsed. Returns std::nullopt when the input ends.
	template <typename Value>
	std::optional<Value> ReadParsedValue(const std::string& prompt, const std::string& errorMessage,
		const std::function<std::optional<Value>(const std::string&)>& parse);

	std::optional<Command> ParseCommand(const std::string& inputLine) const;
	std::optional<int> ParseNumber(const std::string& inputLine) const;
	// The position given in the line, or std::nullopt if the line is not a position.
	std::optional<Position> ParsePosition(const std::string& inputLine) const;
	// True if the stream still has text after the values that were read from it.
	bool HasExtraText(std::istream& lineStream) const;

	std::map<char, Command> keys_;
	std::function<bool(std::string&, bool)> line_source_;
	std::function<bool(Command)> command_hook_;
	std::function<void()> replay_boundary_;
	bool reading_command_ = false;
	std::istream& input_;
	std::ostream& output_;
};

#endif

