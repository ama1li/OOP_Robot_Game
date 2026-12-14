#ifndef GAME_APPLICATION_H_
#define GAME_APPLICATION_H_

#include "save_system.h"
#include "game_session.h"
#include <istream>
#include <ostream>

class GameApplication {
public:
	GameApplication(std::istream& input, std::ostream& output);
	void Run();
private:
	enum class ReplaySignal {
		kBoundary,
		kInvalid,
		kLoad
	};
	GameSession::State Play(SaveData& data, bool validate);
	bool Validate(SaveData data);
	bool ReadLayouts(SaveData& data) const;
	std::istream& input_;
	std::ostream& output_;
	SaveSystem saves_;
	std::optional<SaveData> pending_;
};

#endif
