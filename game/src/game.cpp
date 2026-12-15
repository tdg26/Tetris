#include "game.h"

using namespace utils;

#pragma region variables

const std::vector<Piece> piecesTemplate{
	Piece{
		Pieces::I,
		std::vector<int>{
			0,0,0,0,
			0,0,0,0,
			1,1,1,1,
			0,0,0,0
		},
		0, 0,
		Color4f{ 0, 1, 0, 1 },
	},
	Piece{
		Pieces::J,
		std::vector<int>{
			0,0,0,0,
			1,0,0,0,
			1,1,1,1,
			0,0,0,0
		},
		0, 0,
		Color4f{ 1, 0, 0, 1 },
	},
};

const int rows{ 20 };
const int cols{ 10 };
const float blockSize{ g_WindowWidth / cols };
Piece currentPiece{};
std::vector<int> grid{};
std::vector<Piece> pieces{};

const float dropInterval{ 0.5 };
float dropTimer{};

#pragma endregion variables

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
	grid.clear();
	for (int row{}; row < rows; ++row) {
		for (int col{}; col < cols; ++col) {
			grid.push_back(-1);
		}
	}
	NewPiece();
}
void DrawGrid() {
	
	for (int row{}; row < rows; ++row) {
		for (int col{}; col < cols; ++col) {
			int cellInfo{ GetCell(row, col) };
			if (cellInfo == -1) {
				SetColor(g_White);
			}
			else {
				SetColor(piecesTemplate[cellInfo].color);
			}
			DrawRect(col * blockSize, row * blockSize, blockSize, blockSize);
		}
	}
}

void NewPiece() {
	Piece nPiece{ piecesTemplate.at(RandomInRange(0, piecesTemplate.size() - 1)) };
	currentPiece = nPiece;
}

void UpdatePieces(float dt) {
	dropTimer += dt;
	if (dropTimer >= dropInterval) {
		dropTimer -= dropInterval;
		MovePiece(0);
	}
	//if (RandomInRange(0, 100) == 1) {
	//	NewPiece();
	//}
}

void DrawPieces() {
	SetColor(currentPiece.color);
	for (int idx{}; idx < static_cast<int>(currentPiece.matrix.size()); ++idx) {
		if (currentPiece.matrix[idx] == 0) continue;
		int col{ idx % 4 };
		int row{ idx / 4 };
		FillRect(
			(currentPiece.col + col) * blockSize,
			(currentPiece.row + row) * blockSize,
			blockSize, blockSize
		);
	}
}

void MovePiece(int direction) { // -1 = left, 0 = under, 1 = right
	switch (direction) {
	case 0: {
				bool valid{ ValidateTranslation(currentPiece.row + 1, 0) };
				std::cout << valid << std::endl;
				if (valid) {
					++currentPiece.row;
				}
				break;
			}
	case -1:
		break;
	case 1:
		break;
	default:
		break;
	}
}

int GetCell(int row, int col) { // -2 = out of bounds; -1 = empty
	if (col < 0 || row >= rows || col > cols) return -2;
	return grid.at(row * cols + col);
}

bool ValidateTranslation(int pRow, int pCol) {
	bool valid{ true };
	for (int idx{}; idx < static_cast<int>(currentPiece.matrix.size()); ++idx) {
		if (currentPiece.matrix[idx] == 0) continue;
		int pColCell{ idx % 4 + pCol }; // potential column/row of one cell in the matrix
		int pRowCell{ idx / 4 + pRow };
		if (GetCell(pRowCell, pColCell) != -1) {
			valid = false;
		}
	}
}

#pragma endregion