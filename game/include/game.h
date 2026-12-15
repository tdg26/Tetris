#pragma once

#include "engine/pch.h"
#include "vector"
#include <iostream>

#pragma region gameInformation

std::string g_WindowTitle{ "Tetris" };
float g_WindowWidth{ 300.f };
float g_WindowHeight{ 600.f };

#pragma endregion gameInformation

#pragma region myStructs



#pragma endregion

#pragma region myVariables

const Color4f g_White{ 1, 1, 1, 1 };

enum class Pieces {
	I,
	J,
	L,
	O,
	S,
	Z,
	T
};
struct Block {
	float x;
	float y;
	float size;
};
struct Piece {
	Pieces type;
	std::vector<int> matrix;
	Point2f position;
	Color4f color;
};
std::vector<Piece> g_Pieces{
	Piece{
		Pieces::I,
		std::vector<int>{
			0,0,0,0, // upper row
			1,1,1,1  // lower row
		},
		Point2f{},
		Color4f{ 0, 1, 0, 1 },
	},
	Piece{
		Pieces::J,
		std::vector<int>{
			1,0,0,0,
			1,1,1,1
		},
		Point2f{},
		Color4f{1, 0, 0, 1},
	},
};
std::vector<Piece> g_ActivePieces{};
struct Grid {
	int rows;
	int cols;
	std::vector<Block> blocksArray;
};

const int g_Rows{ 20 };
const int g_Cols{ 10 };
const float g_BlockSize{ g_WindowWidth / g_Cols };
Grid g_Grid{
	g_Rows,
	g_Cols
};

#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations

int RandomInRange(int min, int max);

void Init();
void DrawGrid();
void NewPiece();
void UpdatePieces(float dt);
void DrawPieces();

#pragma endregion
