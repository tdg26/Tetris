#pragma once

#include "engine/pch.h"
#include "vector"
#include <unordered_map>
#include <iostream>
#include <optional>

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
enum class MovementDirection {
	left = -1,
	under = 0,
	right = 1,
	rotate = 2,
	hardDrop = 3
};

#pragma endregion myEnums

#pragma region myStructs

struct Piece {
	Pieces type;
	std::vector<int> matrix;
	std::vector<std::vector<int>> matrices;
	int col = 3;
	int row = -1;
	Color4f color;
	Rectf rect;
	bool placed;
	int rotationIndex;
};
struct Input {
	MovementDirection direction;
	float initialDelay;
	float repeatInterval;
	bool holding;
	float cooldown;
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
void UpdateInput(float dt);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations

int RandomInRange(int min, int max);

void Init();
void DrawGrid();
void NewPiece();
void UpdatePieces(float dt);
void DrawPieces();
void MovePiece(MovementDirection direction);
void PlacePiece();

int GetCell(int row, int col);
void SetCell(int row, int col, int value);
bool ValidateTranslation(int pRow, int pCol);
bool ValidateRotation(const std::vector<int>& pMatrix);
bool ValidateMatrix(const std::vector<int>& pMatrix, int pRow, int pCol);

#pragma endregion
