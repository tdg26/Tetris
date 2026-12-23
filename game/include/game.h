#pragma once

#include "engine/pch.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <iostream>
#include <optional>
#include <json.hpp>
#include <fstream>
//#include <algorithm>
#include <random>

using json = nlohmann::json;

#pragma region gameInformation

std::string g_WindowTitle{ "Tetris" };
float g_WindowWidth{ 300.f };
float g_WindowHeight{ 690.f };

#pragma endregion gameInformation

#pragma region myEnums

enum class Pieces {
	I,
	J,
	L,
	O,
	S,
	T,
	Z
};
enum class MovementDirection {
	left = -1,
	under = 0,
	right = 1,
	rotate = 2,
	hardDrop = 3,
	gravity = 4,
};
enum class Scores {
	drop = 1,
	place = 10,
	rowClear = 85
};
enum class ButtonAction {
	newGame,
	pause
};

#pragma endregion myEnums

#pragma region myStructs

struct Piece {
	Pieces type;
	std::vector<int> matrix;
	std::vector<std::vector<int>> matrices;
	int col;
	int row;
	Color4f color;
	Rectf rect;
	bool placed;
	int rotationIndex;
	bool grounded;
};
struct Input {
	MovementDirection direction;
	float initialDelay;
	float repeatInterval;
	bool holding;
	float cooldown;
};
struct Player {
	int score = 0;
	int hiScore = 0;
	std::vector<int> grid;
	int pieceIdx = -1;
	int pieceCol;
	int pieceRow;
	int rotationIndex;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Player, score, hiScore, grid, pieceIdx, pieceCol, pieceRow, rotationIndex);

struct Button {
	std::string name;
	Color4f color;
	ButtonAction action;
	Point2f position;
	float size;
	std::string iconStr;
	std::string icon2Str;
	utils::Texture icon;
	utils::Texture icon2; // icon upon first click, after second click switches back to icon and so on
	int currIcon = 1;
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

void Init(bool newGame);
void DrawGrid();
void NewPiece();
void UpdatePieces(float dt);
void DrawPiece();
bool IsGrounded();
void MovePiece(MovementDirection direction);
void PlacePiece();
void UpdateLock(float dt);
void ClearFullRows();
bool CheckLoss(const std::vector<int>& matrix);
void UpdateHiScore();

int GetCell(int row, int col);
void SetCell(int row, int col, int value);
bool ValidateTranslation(int pRow, int pCol);
bool ValidateRotation(const std::vector<int>& pMatrix);
bool ValidateMatrix(const std::vector<int>& pMatrix, int pRow, int pCol);

void LoadResources();
void FreeResources();
void UpdateHud();
void AddScore(Scores add);
void DrawHud();

int GetRandomPiece();

void PrintColor(const Color4f& color);
void UpdateSin();
int Clamp(int n, int min, int max);
float Clampf(float n, float min, float max);

std::string GetSavePath();
void Save(const Player& data);
Player Load();
void LoadPreviousGrid();
void AutoSave(float dt);

#pragma endregion
