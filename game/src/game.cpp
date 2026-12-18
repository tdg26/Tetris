#include "game.h"
#include "matrices.h"

using namespace utils;

#pragma region variables

const std::vector<Piece> piecesTemplate{
	Piece{
		Pieces::I,
		pieceMatrices[0][0],
		pieceMatrices[0],
		0, 0,
		Color4f{ 0, 1, 0, 1 },
	},
	Piece{
		Pieces::J,
		pieceMatrices[1][0],
		pieceMatrices[1],
		0, 0,
		Color4f{ 1, 0, 0, 1 },
	},
};

const int rows{ 20 };
const int cols{ 10 };
const float blockSize{ g_WindowWidth / cols };
std::optional<Piece> currentPiece{};
std::vector<int> grid{};
std::vector<Piece> pieces{};

const float dropInterval{ 0.5 };
const float inputInterval{ 0.5 };
float dropTimer{};
float inputTimer{};

// to do: std unordered map with WASD/arrow keys as the keys and a vector as the value containing a boolean describing the held state and a float for the amount of time its being held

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
	UpdateInput(elapsedSec);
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

void UpdateInput(float dt) {
	inputTimer += dt;
	if (inputTimer < inputInterval) {
		return;
	}
	inputTimer -= inputInterval;

	const Uint8* keys = SDL_GetKeyboardState(nullptr);
	if (keys[SDL_SCANCODE_A]) {
		MovePiece(MovementDirection::left);
	}
	else if (keys[SDL_SCANCODE_D]) {
		MovePiece(MovementDirection::right);
	}

	if (keys[SDL_SCANCODE_S]) {
		MovePiece(MovementDirection::under);
	}
	if (keys[SDL_SCANCODE_W]) {
		MovePiece(MovementDirection::rotate);
	}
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
				//SetColor(g_White);
				//DrawRect(col * blockSize, row * blockSize, blockSize, blockSize);
			}
			else {
				SetColor(piecesTemplate.at(cellInfo).color);
				FillRect(col * blockSize, row * blockSize, blockSize, blockSize);
			}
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
		MovePiece(static_cast<MovementDirection>(0));
	}
	//if (RandomInRange(0, 100) == 1) {
	//	NewPiece();
	//}
	if (!currentPiece) {
		NewPiece();
	}
}

void DrawPieces() {
	if (!currentPiece) return;
	SetColor(currentPiece->color);
	for (int idx{}; idx < static_cast<int>(currentPiece->matrix.size()); ++idx) {
		if (currentPiece->matrix[idx] == 0) continue;
		int col{ idx % 4 };
		int row{ idx / 4 };
		FillRect(
			(currentPiece->col + col) * blockSize,
			(currentPiece->row + row) * blockSize,
			blockSize, blockSize
		);
	}
}
void PlacePiece() {
	currentPiece->placed = true;
	for (int idx{}; idx < static_cast<int>(currentPiece->matrix.size()); ++idx) {
		if (currentPiece->matrix[idx] == 0) continue;
		int row{ idx / 4 + currentPiece->row };
		int col{ idx % 4 + currentPiece->col };
		SetCell(row, col, static_cast<int>(currentPiece->type));
	}
	currentPiece.reset();
}

void MovePiece(MovementDirection direction) { // -1 = left, 0 = under, 1 = right
	if (!currentPiece || currentPiece->placed) return;
	switch (direction) {
	case MovementDirection::under: {
		bool valid{ ValidateTranslation(currentPiece->row + 1, currentPiece->col) };
		if (valid) {
			++currentPiece->row;
		}
		else {
			PlacePiece();
		}
		break;
	}
	case MovementDirection::left: {
		bool valid{ ValidateTranslation(currentPiece->row, currentPiece->col - 1) };
		if (valid) {
			--currentPiece->col;
		}
		break;
	}
	case MovementDirection::right: {
		bool valid{ ValidateTranslation(currentPiece->row, currentPiece->col + 1) };
		if (valid) {
			++currentPiece->col;
		}
		break;
	}
	case MovementDirection::rotate: {
		int nextMatrixIndex{ currentPiece->rotationIndex + 1 };
		if (nextMatrixIndex >= currentPiece->matrices.size()) {
			nextMatrixIndex = 0;
		}
		bool valid{ ValidateRotation(currentPiece->matrices[nextMatrixIndex]) };
		if (valid) {
			currentPiece->matrix = currentPiece->matrices[nextMatrixIndex];
			currentPiece->rotationIndex = nextMatrixIndex;
		}
		break;
	}
	default:
		break;
	}
}

int GetCell(int row, int col) { // -2 = out of bounds; -1 = empty
	if (row < 0 || col < 0 || row >= rows || col >= cols) { return -2; }
	return grid.at(row * cols + col);
}

void SetCell(int row, int col, int value) {
	grid.at(row * cols + col) = value;
}

bool ValidateTranslation(int pRow, int pCol) {
	for (int idx{}; idx < static_cast<int>(currentPiece->matrix.size()); ++idx) {
		if (currentPiece->matrix[idx] == 0) continue;
		int pColCell{ idx % 4 + pCol }; // potential column/row of one cell in the matrix
		int pRowCell{ idx / 4 + pRow };
		if (GetCell(pRowCell, pColCell) != -1) {
			//std::cout << "blocked at row " << pRowCell << " col " << pCol
			//	<< " value " << GetCell(pRowCell, pColCell) << '\n';
			return false;
		}
	}
	return true;
}

bool ValidateRotation(const std::vector<int>& pMatrix) {
	for (int idx{}; idx < static_cast<int>(pMatrix.size()); ++idx) {
		if (pMatrix[idx] == 0) continue;
		int pColCell{ idx % 4 + currentPiece->col };
		int pRowCell{ idx / 4 + currentPiece->row };
		if (GetCell(pRowCell, pColCell) != -1) {
			//std::cout << "blocked at row " << pRowCell << " col " << pCol
			//	<< " value " << GetCell(pRowCell, pColCell) << '\n';
			return false;
		}
	}
	return true;
}

#pragma endregion