#pragma once

#include "engine/pch.h"
#include "vector"
#include <iostream>

#pragma region gameInformation

std::string g_WindowTitle{ "Tetris" };
float g_WindowWidth{ 300.f };
float g_WindowHeight{ 600.f };

#pragma endregion gameInformation

#pragma region myEnums

enum class Pieces {
	I,
	J,
	L,
	O,
	S,
	Z,
	T
};

#pragma endregion myEnums

#pragma region myStructs

struct Piece {
	Pieces type;
	std::vector<int> matrix;
	int col;
	int row;
	Color4f color;
	Rectf rect;
};

#pragma endregion myStructs

#pragma region myVariables

const Color4f g_White{ 1, 1, 1, 1 };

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
void MovePiece(int direction);

int GetCell(int row, int col);
bool ValidateTranslation(int pRow, int pCol);

#pragma endregion
