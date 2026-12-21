#pragma once

#include "game.h"

struct SaveData {
	Player plr;
};

std::string GetSavePath();
void Save(const SaveData& data);
SaveData Load();