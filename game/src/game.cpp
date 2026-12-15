#include "game.h"

using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start() {
	std::srand(static_cast<unsigned int>(time(nullptr)));
	Init();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0, 0, 0); // Clear the background with a default color
	DrawGrid();
	DrawPieces();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	UpdatePieces(elapsedSec);
}

// Delete textures and free other resources here.
void End()
{
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{
}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions

int RandomInRange(int min, int max) {
	const int range{ (max - min) + 1 };
	return min + std::rand() % range;
}

void Init() {
	g_Grid.blocksArray.clear();
	for (int row{}; row < g_Grid.rows; ++row) {
		float y{ static_cast<float>(row) * g_BlockSize };
		for (int col{}; col < g_Grid.cols; ++col) {
			g_Grid.blocksArray.push_back(Block{
				static_cast<float>(col)*g_BlockSize, y, g_BlockSize
			});
		}
	}
}
void DrawGrid() {
	for (Block block : g_Grid.blocksArray) {
		SetColor(g_White);
		DrawRect(block.x, block.y, block.size, block.size);
	}
}

void NewPiece() {
	Piece nPiece{ g_Pieces.at(RandomInRange(0, g_Pieces.size()-1)) };
	g_ActivePieces.push_back(nPiece);
}

void UpdatePieces(float dt) {
	for (Piece& piece : g_ActivePieces) {
		piece.position.y += 0.5f;
	}
	if (RandomInRange(0, 100) == 1) {
		NewPiece();
	}
}
void DrawPieces() {
	for (const Piece& piece : g_ActivePieces) {
		for (int idx : piece.matrix) {
			int value{ piece.matrix[idx] };
			if (value == 0) continue;
			if (idx <= 4) { // upper row
				SetColor(piece.color);
				FillRect(piece.position.x + idx * g_BlockSize, piece.position.y, g_BlockSize, g_BlockSize);
			}
			else { // lower row
				idx -= 5;
				SetColor(piece.color);
				FillRect(piece.position.x + idx * g_BlockSize, piece.position.y + g_BlockSize, g_BlockSize, g_BlockSize);
			}
		}
	}
}

#pragma endregion