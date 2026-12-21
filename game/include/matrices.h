#pragma once

#include "game.h"

const std::vector<std::vector<std::vector<int>>> pieceMatrices{
	// I
	std::vector<std::vector<int>>{
		{
			0,0,0,0,
			1,1,1,1,
			0,0,0,0,
			0,0,0,0
		},
		{
			0,0,1,0,
			0,0,1,0,
			0,0,1,0,
			0,0,1,0
		},
		{
			0,0,0,0,
			0,0,0,0,
			1,1,1,1,
			0,0,0,0
		},
		{
			0,1,0,0,
			0,1,0,0,
			0,1,0,0,
			0,1,0,0
		},
	},
	// J
	std::vector<std::vector<int>>{
		std::vector<int>{
			0,0,0,0,
			1,0,0,0,
			1,1,1,0,
			0,0,0,0
		},
		std::vector<int>{
			0,1,1,0,
			0,1,0,0,
			0,1,0,0,
			0,0,0,0
		},
			std::vector<int>{
			0,0,0,0,
			0,1,1,1,
			0,0,0,1,
			0,0,0,0
		},
			std::vector<int>{
			0,0,0,0,
			0,0,1,0,
			0,0,1,0,
			0,1,1,0
		},
	},
	// L
	std::vector<std::vector<int>>{
		std::vector<int>{
			0,0,0,0,
			0,0,0,1,
			0,1,1,1,
			0,0,0,0
		},
		std::vector<int>{
			0,0,0,0,
			0,1,0,0,
			0,1,0,0,
			0,1,1,0
		},
			std::vector<int>{
			0,0,0,0,
			1,1,1,0,
			1,0,0,0,
			0,0,0,0
		},
			std::vector<int>{
			0,1,1,0,
			0,0,1,0,
			0,0,1,0,
			0,0,0,0
		},
	},
	// O
	std::vector<std::vector<int>>{
		std::vector<int>{
			0,0,0,0,
			0,1,1,0,
			0,1,1,0,
			0,0,0,0
		}
	},
	// S
	std::vector<std::vector<int>>{
		std::vector<int>{
			0,0,1,1,
			0,1,1,0,
			0,0,0,0,
			0,0,0,0
		},
		std::vector<int>{
			0,0,0,0,
			0,0,1,0,
			0,0,1,1,
			0,0,0,1
		},
		std::vector<int>{
			0, 0, 0, 0,
			0, 0, 1, 1,
			0, 1, 1, 0,
			0, 0, 0, 0,
		},
		std::vector<int>{
			0, 0, 0, 0,
			0, 1, 0, 0,
			0, 1, 1, 0,
			0, 0, 1, 0,
		},
	},
	// T
	std::vector<std::vector<int>>{
		std::vector<int>{
			0, 0, 0, 0,
			0, 1, 0, 0,
			1, 1, 1, 0,
			0, 0, 0, 0
		},
		std::vector<int>{
			0, 1, 0, 0,
			0, 1, 1, 0,
			0, 1, 0, 0,
			0, 0, 0, 0
		},
		std::vector<int>{
			0, 0, 0, 0,
			1, 1, 1, 0,
			0, 1, 0, 0,
			0, 0, 0, 0
		},
		std::vector<int>{
			0, 0, 1, 0,
			0, 1, 1, 0,
			0, 0, 1, 0,
			0, 0, 0, 0
		},
	},
	// Z
	std::vector<std::vector<int>>{
		std::vector<int>{
			1, 1, 0, 0,
			0, 1, 1, 0,
			0, 0, 0, 0,
			0, 0, 0, 0
		},
		std::vector<int>{
			0, 0, 0, 1,
			0, 0, 1, 1,
			0, 0, 1, 0,
			0, 0, 0, 0
		},
		std::vector<int>{
			0, 0, 0, 0,
			0, 1, 1, 0,
			0, 0, 1, 1,
			0, 0, 0, 0,
		},
		std::vector<int>{
			0, 0, 0, 0,
			0, 0, 1, 0,
			0, 1, 1, 0,
			0, 1, 0, 0,
		},
	},
};