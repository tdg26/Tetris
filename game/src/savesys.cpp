#include "savesys.h"

using json = nlohmann::json;

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Player, score, hiScore);
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(SaveData, Player);

std::string GetSavePath() {
	char* preferredPath{ SDL_GetPrefPath("tdg26", "Tetris") };
	std::string path{ std::string(preferredPath) + "save.json" };
	SDL_free(preferredPath);
	return path;
}

void Save(const SaveData& data) {
}
