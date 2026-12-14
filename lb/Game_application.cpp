#include "game_application.h"
#include "game.h"
#include "file_visualization.h"
#include "fixed_levels.h"
#include "random_levels.h"
#include <fstream>
#include <filesystem>
#include <sstream>
#include <random>
#include <iostream>
#include "replay_output.h"
#include "level_validator.h"

GameApplication::GameApplication(std::istream& input, std::ostream& output) : input_(input), output_(output) {
}

bool GameApplication::ReadLayouts(SaveData& data) const {
	std::ifstream file("levels.txt");
	if (!file) {
		output_ << "Cannot open levels.txt.\n";
		return false;
	}
	std::string row, layout;
	while (file >> row) {
		if (row.size() != GameLevel::kColumns || row.find_first_not_of(GameLevel::kLayoutSymbols) != std::string::npos) {
			return false;
		}
		layout += row;
		if (layout.size() == GameLevel::kLayoutSize) {
			if (!LevelValidator().IsValid(layout)) {
				output_ << "Invalid level " << data.layouts.size() + 1 << ": blocked spawn or unreachable enemy.\n";
				return false;
			}
			data.layouts.push_back(layout);
			layout.clear();
		}
	}
	return layout.empty() && !data.layouts.empty() && data.layouts.size() <= 100;
}

bool GameApplication::Validate(SaveData data) {
	try {
		Play(data, true);
	}
	catch (ReplaySignal signal) {
		return signal == ReplaySignal::kBoundary;
	}
	return false;
}

GameSession::State GameApplication::Play(SaveData& data, bool validate) {
	ReplayOutput buffer(output_.rdbuf(), validate || !data.inputs.empty());
	std::ostream display(&buffer);
	ConsoleInputReader reader(input_, display);
	if (!reader.SetKeys(data.keys)) {
		return GameSession::State::kError;
	}
	std::size_t cursor = 0;
	const std::size_t replaySize = data.inputs.size();
	reader.SetReplayBoundary([&] {
		if (!validate && cursor == replaySize) {
			buffer.Show();
		}
		});
	reader.SetLineSource([&](std::string& line, bool command) {
		if (cursor < replaySize) {
			line = data.inputs[cursor++];
			return true;
		}
		if (validate) {
			throw command ? ReplaySignal::kBoundary : ReplaySignal::kInvalid;
		}
		if (!std::getline(input_, line)) {
			return false;
		}
		data.inputs.push_back(line);
		return true;
		});
	reader.SetCommandHook([&](ConsoleInputReader::Command command) {
		using Command = ConsoleInputReader::Command;
		if (command != Command::kSave && command != Command::kLoad) {
			return false;
		}
		if (validate || cursor < replaySize) {
			throw ReplaySignal::kInvalid;
		}
		data.inputs.pop_back();
		if (command == Command::kSave) {
			display << (saves_.Save(data, "save.txt") ? "Saved.\n" : "Save failed.\n");
		}
		else {
			auto candidate = saves_.Load("save.txt");
			if (candidate && Validate(*candidate)) {
				pending_ = std::move(candidate);
				throw ReplaySignal::kLoad;
			}
			display << "Invalid save. Current game unchanged.\n";
		}
		return true;
		});
	LevelRunner runner(reader, display, [&] { buffer.BeginFrame(); });
	if (data.mode == 1) {
		return Game<FixedLevels, FileVisualization>(FixedLevels(data.layouts), runner, data.seed).Run();
	}
	if (data.mode == 2) {
		return Game<RandomLevels<3>, FileVisualization>(RandomLevels<3>(), runner, data.seed).Run();
	}
	return Game<RandomLevels<0>, FileVisualization>(RandomLevels<0>(), runner, data.seed).Run();
}

void GameApplication::Run() {
	ConsoleInputReader menu(input_, output_);
	if (!menu.LoadKeys("controls.txt")) {
		output_ << (std::ifstream("controls.txt") ? "Invalid controls file. " :
			"Cannot open controls.txt. ");
		output_ << "Default controls: w/s/a/d/u/v/e/q/p/l.\n";
	}
	while (true) {
		auto choice = menu.ReadNumber("1 Fixed levels, 2 Random levels, 3 Endless, 4 Load, 0 Quit: ", 0, 4);
		if (!choice || *choice == 0) {
			return;
		}
		SaveData data;
		if (*choice == 4) {
			auto candidate = saves_.Load("save.txt");
			if (!candidate || !Validate(*candidate)) {
				output_ << "Invalid save.\n";
				continue;
			}
			data = std::move(*candidate);
		}
		else {
			data.mode = *choice;
			data.seed = std::random_device{}();
			data.keys = menu.GetKeys();
			if (data.mode == 1 && !ReadLayouts(data)) {
				output_ << "Invalid levels.txt.\n";
				continue;
			}
		}
		while (true) {
			try {
				const auto state = Play(data, false);
				if (state == GameSession::State::kVictory) {
					output_ << "All levels completed. You win!\n";
				}
				else if (state == GameSession::State::kDefeat) {
					output_ << "Game over. You lost.\n";
				}
				else if (state == GameSession::State::kError) {
					output_ << "Level initialization failed.\n";
				}
				break;
			}
			catch (ReplaySignal signal) {
				if (signal != ReplaySignal::kLoad || !pending_) {
					output_ << "Replay failed.\n";
					break;
				}
				data = std::move(*pending_);
				pending_.reset();
			}
		}
	}
}
