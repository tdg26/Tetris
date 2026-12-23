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
		Color4f{ 1, 0.5, 0, 1 },
	},
	Piece{
		Pieces::L,
		pieceMatrices[2][0],
		pieceMatrices[2],
		0, 0,
		Color4f{ 1, 0, 1, 1 },
	},
	Piece{
		Pieces::O,
		pieceMatrices[3][0],
		pieceMatrices[3],
		0, 0,
		Color4f{ 0, 0.7, 1, 1 },
	},
	Piece{
		Pieces::S,
		pieceMatrices[4][0],
		pieceMatrices[4],
		0, 0,
		Color4f{ 1, 1, 0, 1 },
	},
	Piece{
		Pieces::T,
		pieceMatrices[5][0],
		pieceMatrices[5],
		0, 0,
		Color4f{ 1, 0, 0, 1 },
	},
	Piece{
		Pieces::Z,
		pieceMatrices[6][0],
		pieceMatrices[6],
		0, 0,
		Color4f{ 0, 0, 1, 1 },
	},
};

std::mt19937 rng{ std::random_device{}() };

const int rows{ 23 };
const int cols{ 10 };
const int maxRow{ 3 };
bool paused{};
const float blockSize{ g_WindowWidth / cols };
std::optional<Piece> currentPiece{};
std::vector<int> grid{};

Player plr{};

int displayedScore{ -1 };
int displayedHiScore{ -1 };
utils::Texture scoreTexture{};
utils::Texture hiScoreTexture{};
const std::string scoreFont{ "./fonts/Arial.ttf" };
const Point2f scorePos{ blockSize * 5.f, 82.f };
const Point2f hiScorePos{ blockSize * 5.f, 120.f };
const int scoreSize{ 60 };
const int hiScoreSize{ 20 };

float totalTime{};

const float dropInterval{ 0.5f };
float dropTimer{};

const float lockDelay{ 0.5f };
float lockTimer{};
const float autoSaveDelay{ 5.f };
float autoSaveTimer{};

float sineF{}; // rapidly changing float based on a sin function to add the transparnecy flashing on pieces that can't drop further but aren't locked in place yet

const std::vector<int> columnOffsets{ 0, 1, -1, 2, -2 };

std::vector<int> sevenBag{}; // piece randomization: take all 7 and randomize the order

std::unordered_map<SDL_Scancode, Input> input = {
	{ SDL_Scancode::SDL_SCANCODE_W, Input{ MovementDirection::rotate, 0.35f, 0.12f } },
	{ SDL_Scancode::SDL_SCANCODE_A, Input{ MovementDirection::left, 0.1f, 0.05f } },
	{ SDL_Scancode::SDL_SCANCODE_S, Input{ MovementDirection::under, 0.05f, 0.05f } },
	{ SDL_Scancode::SDL_SCANCODE_D, Input{ MovementDirection::right, 0.1f, 0.05f } },
	{ SDL_Scancode::SDL_SCANCODE_SPACE, Input{ MovementDirection::hardDrop, 0.5f, 1.f } },
};

std::vector<Button> buttons{
	Button{
		"New game",
		g_White,
		ButtonAction::newGame,
		Point2f{ 30.f, 30.f },
		0.18f,
		"./sprites/new game.png",
		"./sprites/new game.png",
	},
	Button{
		"Pause",
		g_White,
		ButtonAction::pause,
		Point2f{g_WindowWidth - 30.f, 30.f},
		0.18f,
		"./sprites/pause.png",
		"./sprites/play.png",
	}
};

#pragma endregion variables

#pragma region saving

std::string GetSavePath() {
	char* preferredPath{ SDL_GetPrefPath("tdg26", "Tetris") };
	std::string path{ std::string(preferredPath) + "save.json" };
	SDL_free(preferredPath);
	return path;
}

void Save(const Player& data) {
	plr.grid = grid;
	if (currentPiece) {
		plr.pieceRow = currentPiece->row;
		plr.pieceCol = currentPiece->col;
		plr.pieceIdx = static_cast<int>(currentPiece->type);
		plr.rotationIndex = currentPiece->rotationIndex;
	}
	std::cout << "saving\n";
	std::ofstream file(GetSavePath());
	file << json(data).dump(4);
}

Player Load() {
	std::ifstream file(GetSavePath());
	if (!file) {
		std::cout << "no save found: returning default\n";
		return Player{};
	}

	try {
		std::cout << "loaded successfully\n";
		auto parsed{ json::parse(file).get<Player>() };
		parsed.pieceCol = Clamp(parsed.pieceCol, 0, cols-1);
		parsed.pieceRow = Clamp(parsed.pieceRow, 0, rows-1);
		parsed.rotationIndex = Clamp(parsed.rotationIndex, 0, 3);
		return parsed;
	}
	catch (const json::exception&) {
		std::cout << "corrupted save\n";
		return Player{}; // corrupted or outdated save
	}
}

void LoadPreviousGrid() {
	grid.clear();
	grid = plr.grid;
}

void AutoSave(float dt) {
	autoSaveTimer += dt;
	if (autoSaveTimer >= autoSaveDelay) {
		autoSaveTimer -= autoSaveDelay;
		Save(plr);
	}
}


#pragma endregion saving

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start() {
	std::srand(static_cast<unsigned int>(time(nullptr)));
	
	plr = Load();
	LoadPreviousGrid();

	LoadResources();
	Init(false);
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0, 0, 0); // Clear the background with a default color
	DrawGrid();
	DrawPiece();
	DrawHud();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	totalTime += elapsedSec;
	if (paused) return;
	UpdatePieces(elapsedSec);
	UpdateInput(elapsedSec);
	UpdateLock(elapsedSec);
	UpdateSin();
	UpdateHud();
	AutoSave(elapsedSec);
}

// Delete textures and free other resources here.
void End() {
	Save(plr);
	FreeResources();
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
void OnMouseUpEvent(const SDL_MouseButtonEvent& e) {
	for (Button& btn : buttons) {
		float width{ btn.icon.width * btn.size };
		float height{ btn.icon.height * btn.size };
		if (!IsPointInRect(e.x, e.y, btn.position.x - width / 2.f, btn.position.y - height / 2.f, width, height)) continue;
		//std::cout << "clicked " << btn.name << std::endl;
		switch (btn.action) {
		case ButtonAction::newGame:
			UpdateHiScore();
			Init(true);
			paused = false;
			buttons[1].currIcon = 1; // restarting should also unpause the game
			break;
		case ButtonAction::pause:
			paused = !paused;
			break;
		default:
			break;
		}
		if (btn.currIcon == 1) {
			btn.currIcon = 2;
		}
		else {
			btn.currIcon = 1;
		}
	}
}

void UpdateInput(float dt) {
	const Uint8* keys = SDL_GetKeyboardState(nullptr);
	for (std::pair<const SDL_Scancode, Input>& n : input) {
		if (!keys[n.first]) {
			n.second.holding = false;
			continue;
		}
		if (!n.second.holding) { // fresh press
			n.second.holding = true;
			n.second.cooldown = n.second.initialDelay;
			MovePiece(n.second.direction);
		}
		else { // held press
			n.second.cooldown -= dt;
			if (n.second.cooldown <= 0.f) {
				n.second.cooldown += n.second.repeatInterval;
				MovePiece(n.second.direction);
			}
		}
	}
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions

int RandomInRange(int min, int max) {
	const int range{ (max - min) + 1 };
	return min + std::rand() % range;
}

void Init(bool newGame) {
	grid.clear();
	//pieces.clear();
	currentPiece.reset();
	if (plr.grid.size() == rows * cols && !newGame) {
		grid = plr.grid; // get saved grid
	}
	else {
		plr.score = 0;
		grid.assign(rows * cols, -1); // new grid
	}
	if (plr.pieceIdx == -1 || newGame) {
		NewPiece();
	}
	else {
		currentPiece = piecesTemplate.at(plr.pieceIdx);
		currentPiece->row = plr.pieceRow;
		currentPiece->col = plr.pieceCol;
		currentPiece->rotationIndex = plr.rotationIndex;
		currentPiece->matrix = currentPiece->matrices.at(currentPiece->rotationIndex);
	}
}
void DrawGrid() {
	for (int row{}; row < rows; ++row) {
		if (row == maxRow) {
			SetColor(1, 0, 0);
			DrawLine(0.f, row * blockSize, g_WindowWidth, row * blockSize);
		}
		for (int col{}; col < cols; ++col) {
			int cellInfo{ GetCell(row, col) };
			if (cellInfo == -1) {
				//SetColor(g_White);
				//DrawRect(col * blockSize, row * blockSize, blockSize, blockSize);
			}
			else {
				//std::cout << cellInfo << std::endl;
				//std::cout << "Draw grid\n";
				//PrintColor(piecesTemplate.at(cellInfo).color);
				SetColor(piecesTemplate.at(cellInfo).color);
				FillRect(col * blockSize, row * blockSize, blockSize, blockSize);
			}
		}
	}
}

void NewPiece() {
	currentPiece = piecesTemplate.at(GetRandomPiece());
	currentPiece->row = -1;
	currentPiece->col = 3;
	plr.pieceCol = currentPiece->col;
	plr.pieceRow = currentPiece->row;
	plr.pieceIdx = static_cast<int>(currentPiece->type);
}

void UpdatePieces(float dt) {
	dropTimer += dt;
	if (dropTimer >= dropInterval) {
		dropTimer -= dropInterval;
		MovePiece(MovementDirection::gravity);
	}
	//if (RandomInRange(0, 100) == 1) {
	//	NewPiece();
	//}
	
	if (!currentPiece) {
		NewPiece();
	}
	else {
		plr.pieceCol = currentPiece->col;
		plr.pieceRow = currentPiece->row;
		plr.pieceIdx = static_cast<int>(currentPiece->type);
	}
}

void DrawPiece() {
	if (!currentPiece) return;
	
	if (currentPiece->grounded && lockTimer > 0.1f) { 
		// if the piece can't go any further and the user didn't press S or space immediately to drop it, then flash the piece opacity using the sine value
		SetColor(currentPiece->color.r, currentPiece->color.g, currentPiece->color.b, sineF);
	}
	else {
		SetColor(currentPiece->color);
	}
	//std::cout << "Draw piece:\n";
	//PrintColor(currentPiece->color);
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
	AddScore(Scores::place);
	ClearFullRows();
	bool lost{ CheckLoss(currentPiece->matrix) };
	if (lost) return;
	currentPiece.reset();
}
void ClearFullRows() {
	int cleared{};
	for (int row{ rows - 1 }; row >= 0; ) {
		bool full{ true };
		for (int col{}; col < cols; ++col) {
			if (GetCell(row, col) < 0) {
				full = false;
				break;
			}
		}
		if (full) {
			++cleared;
			for (int r{ row }; r > 0; --r) {
				for (int col{}; col < cols; ++col) {
					SetCell(r, col, GetCell(r - 1, col));
				}
			}
			for (int col{}; col < cols; ++col) {
				SetCell(0, col, -1);
			}
		}
		else {
			--row;
		}
	}
	if (cleared > 0) {
		for (int i{}; i < cleared; ++i) {
			AddScore(Scores::rowClear);
		}
	}
}
bool CheckLoss(const std::vector<int>& matrix) {
	bool lost{};
	for (int idx{}; idx < static_cast<int>(matrix.size()); ++idx) {
		if (matrix[idx] == 0) continue;
		int row{ idx / 4 + currentPiece->row };
		if (row < maxRow) {
			lost = true;
			break;
		}
	}
	//std::cout << lost << std::endl;
	if (lost) {
		UpdateHiScore();
		Init(true);
		return true;
	}
	return false;
}
void UpdateHiScore() {
	if (plr.score > plr.hiScore) {
		plr.hiScore = plr.score;
	}
}
void UpdateLock(float dt) {
	if (!currentPiece) return;
	if (IsGrounded()) {
		currentPiece->grounded = true;
		lockTimer += dt;
		if (lockTimer >= lockDelay) {
			PlacePiece();
			lockTimer = 0.f;
		}
	}
	else {
		currentPiece->grounded = false;
		lockTimer = 0.f;
	}
}
bool IsGrounded() {
	return !ValidateTranslation(currentPiece->row + 1, currentPiece->col);
}
void MovePiece(MovementDirection direction) {
	if (!currentPiece || currentPiece->placed) return;
	switch (direction) {
	case MovementDirection::under: {
		if (ValidateTranslation(currentPiece->row + 1, currentPiece->col)) {
			++currentPiece->row;
			AddScore(Scores::drop);
		}
		else {
			PlacePiece();
		}
		break;
	}
	case MovementDirection::gravity: {
		if (ValidateTranslation(currentPiece->row + 1, currentPiece->col)) {
			++currentPiece->row;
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
		if (nextMatrixIndex >= static_cast<int>(currentPiece->matrices.size())) {
			nextMatrixIndex = 0;
		}
		const std::vector<int>& nextMatrix{ currentPiece->matrices[nextMatrixIndex] };
		for (int offset : columnOffsets) {
			int testCol{ currentPiece->col + offset };
			if (ValidateMatrix(nextMatrix, currentPiece->row, testCol)) {
				currentPiece->col = testCol;
				currentPiece->matrix = nextMatrix;
				currentPiece->rotationIndex = nextMatrixIndex;
				break;
			}
		}
		break;
	}
	case MovementDirection::hardDrop: {
		while (ValidateTranslation(currentPiece->row + 1, currentPiece->col)) {
			++currentPiece->row;
		}
		PlacePiece();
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
	if (row * cols + col >= rows * cols) {
		std::cout << "out of range\n";
		return;
	}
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
			return false;
		}
	}
	return true;
}

bool ValidateMatrix(const std::vector<int>& pMatrix, int pRow, int pCol) {
	for (int idx{}; idx < static_cast<int>(pMatrix.size()); ++idx) {
		if (pMatrix[idx] == 0) continue;
		int pColCell{ idx % 4 + pCol };
		int pRowCell{ idx / 4 + pRow };
		if (GetCell(pRowCell, pColCell) != -1) {
			return false;
		}
	}
	return true;
}

void LoadResources() {
	for (Button& n : buttons) {
		TextureFromFile(n.iconStr, n.icon);
		TextureFromFile(n.icon2Str, n.icon2);
	}
}
void FreeResources() {
	for (Button& n : buttons) {
		DeleteTexture(n.icon);
		DeleteTexture(n.icon2);
	}
	DeleteTexture(scoreTexture);
	DeleteTexture(hiScoreTexture);
}

void UpdateHud() {
	if (plr.score != displayedScore){
		displayedScore = plr.score;
		DeleteTexture(scoreTexture);
		TextureFromString(std::to_string(plr.score), scoreFont, scoreSize, g_White, scoreTexture);
	}
	if (plr.hiScore != displayedHiScore) {
		displayedHiScore = plr.hiScore;
		DeleteTexture(hiScoreTexture);
		std::string hsStr = "High score: " + std::to_string(plr.hiScore);
		TextureFromString(hsStr, scoreFont, hiScoreSize, g_White, hiScoreTexture);
	}
}

void AddScore(Scores add) {
	plr.score += static_cast<int>(add);
	UpdateHiScore();
}

void DrawHud() {
	DrawTexture(scoreTexture, Rectf{ scorePos.x - scoreTexture.width / 2.f, scorePos.y - scoreTexture.height, scoreTexture.width, scoreTexture.height });
	DrawTexture(hiScoreTexture, Rectf{ hiScorePos.x - hiScoreTexture.width / 2.f, hiScorePos.y - hiScoreTexture.height, hiScoreTexture.width, hiScoreTexture.height });
	for (Button& n : buttons) {
		utils::Texture currIcon{};
		if (n.currIcon == 1) {
			currIcon = n.icon;
		}
		else {
			currIcon = n.icon2;
		}
		const float width{ currIcon.width *= n.size };
		const float height{ currIcon.height *= n.size };
		DrawTexture(currIcon, Rectf{ n.position.x - width / 2.f, n.position.y - height / 2.f, width, height });
		//DeleteTexture(currIcon);
	}
}

int GetRandomPiece() {
	if (sevenBag.empty()) {
		for (int i{}; i < 7; ++i) {
			sevenBag.push_back(i);
		}
		std::shuffle(sevenBag.begin(), sevenBag.end(), rng);
	}

	int piece{ sevenBag.back() };
	sevenBag.pop_back();
	return piece;
}

void PrintColor(const Color4f& color) {
	std::cout << color.r << ", " << color.g << ", " << color.b << std::endl;
}

void UpdateSin() {
	sineF = sinf(10.f * totalTime) / 5.f + 0.5f;
}

int Clamp(int n, int min, int max) {
	if (n > max) {
		n = max;
	}
	else if (n < min) {
		n = min;
	}
	return n;
}
float Clampf(float n, float min, float max) {
	if (n > max) {
		n = max;
	}
	else if (n < min) {
		n = min;
	}
	return n;
}

#pragma endregion