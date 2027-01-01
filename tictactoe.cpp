#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum Difficulty { EASY, HARD };

class Board {
private:
    std::vector<std::vector<char>> grid;
    const int size;

public:
    explicit Board(int size = 3)
        : grid(static_cast<std::size_t>(size),
               std::vector<char>(static_cast<std::size_t>(size), ' ')),
          size(size) {}

    void display() const {
        // Header line: four spaces, then 1-based column numbers separated by three spaces
        std::cout << "    ";
        for (int c = 0; c < size; ++c) {
            std::cout << (c + 1);
            if (c + 1 < size) {
                std::cout << "   ";
            }
        }
        std::cout << "\n";

        for (int r = 0; r < size; ++r) {
            std::cout << (r + 1) << "   ";
            for (int c = 0; c < size; ++c) {
                std::cout << grid[r][c];
                if (c + 1 < size) {
                    std::cout << " | ";
                }
            }
            std::cout << "\n";

            if (r + 1 < size) {
                std::cout << "   ";
                for (int c = 0; c < size; ++c) {
                    std::cout << "---";
                    if (c + 1 < size) {
                        std::cout << "+";
                    }
                }
                std::cout << "\n";
            }
        }
    }

    bool isValidMove(int row, int col) const {
        if (row < 0 || row >= size || col < 0 || col >= size) {
            return false;
        }
        return grid[row][col] == ' ';
    }

    bool makeMove(int row, int col, char symbol) {
        if (!isValidMove(row, col)) {
            return false;
        }
        grid[row][col] = symbol;
        return true;
    }

    bool checkWin(char symbol) const {
        if (symbol == ' ') {
            return false;
        }

        // Check rows
        for (int r = 0; r < size; ++r) {
            bool rowWin = true;
            for (int c = 0; c < size; ++c) {
                if (grid[r][c] != symbol) {
                    rowWin = false;
                    break;
                }
            }
            if (rowWin) {
                return true;
            }
        }

        // Check columns
        for (int c = 0; c < size; ++c) {
            bool colWin = true;
            for (int r = 0; r < size; ++r) {
                if (grid[r][c] != symbol) {
                    colWin = false;
                    break;
                }
            }
            if (colWin) {
                return true;
            }
        }

        // Check main diagonal
        bool mainDiagWin = true;
        for (int i = 0; i < size; ++i) {
            if (grid[i][i] != symbol) {
                mainDiagWin = false;
                break;
            }
        }
        if (mainDiagWin) {
            return true;
        }

        // Check anti-diagonal
        bool antiDiagWin = true;
        for (int i = 0; i < size; ++i) {
            if (grid[i][size - 1 - i] != symbol) {
                antiDiagWin = false;
                break;
            }
        }
        return antiDiagWin;
    }

    bool isFull() const {
        for (int r = 0; r < size; ++r) {
            for (int c = 0; c < size; ++c) {
                if (grid[r][c] == ' ') {
                    return false;
                }
            }
        }
        return true;
    }

    char getCell(int row, int col) const {
        if (row < 0 || row >= size || col < 0 || col >= size) {
            return ' ';
        }
        return grid[row][col];
    }

    void reset() {
        for (int r = 0; r < size; ++r) {
            for (int c = 0; c < size; ++c) {
                grid[r][c] = ' ';
            }
        }
    }

    int getSize() const {
        return size;
    }
};

class Player {
private:
    std::string name;
    char symbol;

public:
    Player(const std::string& name, char symbol)
        : name(name), symbol(symbol) {}

    virtual ~Player() {}

    std::string getName() const {
        return name;
    }

    char getSymbol() const {
        return symbol;
    }

    void setName(const std::string& newName) {
        name = newName;
    }

    virtual void getMove(int& row, int& col) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name, char symbol)
        : Player(name, symbol) {}

    void getMove(int& row, int& col) override {
        std::string line;
        if (!std::getline(std::cin, line)) {
            row = -1;
            col = -1;
            return;
        }

        std::istringstream iss(line);
        int r = 0;
        int c = 0;
        char extra = '\0';
        if ((iss >> r >> c) && !(iss >> extra)) {
            row = r - 1;
            col = c - 1;
        } else {
            row = -1;
            col = -1;
        }
    }
};

class AIPlayer : public Player {
private:
    Difficulty difficulty;

    int minimaxHelper(const Board& board, bool isMaximizing, int alpha, int beta) const {
        int score = evaluateBoard(board);
        if (score == 10 || score == -10 || board.isFull()) {
            return score;
        }

        char aiSymbol = getSymbol();
        char opponentSymbol = (aiSymbol == 'O') ? 'X' : 'O';
        int n = board.getSize();

        if (isMaximizing) {
            int best = -1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.isValidMove(r, c)) {
                        Board copy = board;
                        copy.makeMove(r, c, aiSymbol);
                        int val = minimaxHelper(copy, false, alpha, beta);
                        if (val > best) {
                            best = val;
                        }
                        if (best > alpha) {
                            alpha = best;
                        }
                        if (beta <= alpha) {
                            return best;
                        }
                    }
                }
            }
            return best;
        } else {
            int best = 1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.isValidMove(r, c)) {
                        Board copy = board;
                        copy.makeMove(r, c, opponentSymbol);
                        int val = minimaxHelper(copy, true, alpha, beta);
                        if (val < best) {
                            best = val;
                        }
                        if (best < beta) {
                            beta = best;
                        }
                        if (beta <= alpha) {
                            return best;
                        }
                    }
                }
            }
            return best;
        }
    }

    int minimax(const Board& board, bool isMaximizing) const {
        return minimaxHelper(board, isMaximizing, -1000, 1000);
    }

public:
    AIPlayer(const std::string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {}

    Difficulty getDifficulty() const {
        return difficulty;
    }

    void setDifficulty(Difficulty newDifficulty) {
        difficulty = newDifficulty;
    }

    void getMove(int& row, int& col) override {
        row = -1;
        col = -1;
    }

    void getRandomMove(const Board& board, int& row, int& col) const {
        std::vector<std::pair<int, int>> emptyCells;
        int n = board.getSize();
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.isValidMove(r, c)) {
                    emptyCells.push_back(std::make_pair(r, c));
                }
            }
        }

        if (emptyCells.empty()) {
            row = -1;
            col = -1;
            return;
        }

        std::size_t index = static_cast<std::size_t>(std::rand()) % emptyCells.size();
        row = emptyCells[index].first;
        col = emptyCells[index].second;
    }

    int evaluateBoard(const Board& board) const {
        char aiSymbol = getSymbol();
        char opponentSymbol = (aiSymbol == 'O') ? 'X' : 'O';
        if (board.checkWin(aiSymbol)) {
            return 10;
        }
        if (board.checkWin(opponentSymbol)) {
            return -10;
        }
        return 0;
    }

    void getBestMove(const Board& board, int& row, int& col) const {
        int bestScore = -1000;
        row = -1;
        col = -1;

        int n = board.getSize();
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.isValidMove(r, c)) {
                    Board copy = board;
                    copy.makeMove(r, c, getSymbol());
                    int score = minimax(copy, false);
                    if (score > bestScore) {
                        bestScore = score;
                        row = r;
                        col = c;
                    }
                }
            }
        }
    }
};

class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    Player* winner;
    bool exitRequested;

    static std::string trim(const std::string& s) {
        std::size_t start = 0;
        while (start < s.size() &&
               std::isspace(static_cast<unsigned char>(s[start]))) {
            ++start;
        }
        std::size_t end = s.size();
        while (end > start &&
               std::isspace(static_cast<unsigned char>(s[end - 1]))) {
            --end;
        }
        return s.substr(start, end - start);
    }

    void clearPlayers() {
        delete player1;
        delete player2;
        player1 = nullptr;
        player2 = nullptr;
        currentPlayer = nullptr;
        winner = nullptr;
    }

    void playRound() {
        reset();
        while (true) {
            board.display();
            AIPlayer* ai = dynamic_cast<AIPlayer*>(currentPlayer);
            if (ai != nullptr) {
                handleAIMove(ai);
            } else {
                handleHumanMove(currentPlayer);
            }

            if (exitRequested) {
                return;
            }

            if (checkGameEnd()) {
                break;
            }
            switchPlayer();
        }

        board.display();
        displayResult();
    }

public:
    Game()
        : board(3),
          player1(nullptr),
          player2(nullptr),
          currentPlayer(nullptr),
          winner(nullptr),
          exitRequested(false) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }

    ~Game() {
        clearPlayers();
    }

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void start() {
        while (!exitRequested) {
            showMenu();
            if (exitRequested) {
                std::cout << "Thanks for playing. Goodbye!\n";
                return;
            }

            bool playAgain = true;
            while (playAgain) {
                playRound();
                if (exitRequested) {
                    std::cout << "Thanks for playing. Goodbye!\n";
                    return;
                }

                while (true) {
                    std::cout << "Play again? (y/n): ";
                    std::string line;
                    if (!std::getline(std::cin, line)) {
                        exitRequested = true;
                        std::cout << "Thanks for playing. Goodbye!\n";
                        return;
                    }
                    std::string ans = trim(line);
                    if (ans.size() == 1 && (ans[0] == 'y' || ans[0] == 'Y')) {
                        playAgain = true;
                        break;
                    }
                    if (ans.size() == 1 && (ans[0] == 'n' || ans[0] == 'N')) {
                        playAgain = false;
                        break;
                    }
                }
            }
        }
    }

    void showMenu() {
        std::cout << "TIC-TAC-TOE GAME\n"
                  << "================\n"
                  << "1. Player vs Player\n"
                  << "2. Player vs Computer (Easy)\n"
                  << "3. Player vs Computer (Hard)\n"
                  << "4. Exit\n\n";

        while (true) {
            std::cout << "Select game mode: ";
            std::string line;
            if (!std::getline(std::cin, line)) {
                exitRequested = true;
                return;
            }

            std::istringstream iss(line);
            int choice = 0;
            char extra = '\0';
            if ((iss >> choice) && !(iss >> extra) && choice >= 1 && choice <= 4) {
                if (choice == 4) {
                    exitRequested = true;
                    return;
                }
                clearPlayers();
                if (choice == 1) {
                    setupPvP();
                } else if (choice == 2) {
                    setupPvC(EASY);
                } else {
                    setupPvC(HARD);
                }
                return;
            }

            std::cout << "Invalid choice. Please select 1-4.\n";
        }
    }

    void setupPvP() {
        std::cout << "Enter name for Player 1 (X): ";
        std::string name1;
        if (!std::getline(std::cin, name1)) {
            exitRequested = true;
            return;
        }
        name1 = trim(name1);
        if (name1.empty()) {
            name1 = "Player 1";
        }

        std::cout << "Enter name for Player 2 (O): ";
        std::string name2;
        if (!std::getline(std::cin, name2)) {
            exitRequested = true;
            return;
        }
        name2 = trim(name2);
        if (name2.empty()) {
            name2 = "Player 2";
        }

        player1 = new HumanPlayer(name1, 'X');
        player2 = new HumanPlayer(name2, 'O');
    }

    void setupPvC(Difficulty difficulty) {
        std::cout << "Enter your name (X): ";
        std::string name1;
        if (!std::getline(std::cin, name1)) {
            exitRequested = true;
            return;
        }
        name1 = trim(name1);
        if (name1.empty()) {
            name1 = "Player 1";
        }

        player1 = new HumanPlayer(name1, 'X');
        player2 = new AIPlayer("Computer", 'O', difficulty);
    }

    void switchPlayer() {
        if (currentPlayer == player1) {
            currentPlayer = player2;
        } else {
            currentPlayer = player1;
        }
    }

    void handleHumanMove(Player* player) {
        int row = -1;
        int col = -1;
        while (true) {
            std::cout << player->getName() << " (" << player->getSymbol()
                      << "), enter row and column (1-3): ";
            player->getMove(row, col);
            if (std::cin.eof() || (!std::cin && row == -1 && col == -1)) {
                exitRequested = true;
                return;
            }
            if (row < 0 || row >= board.getSize() ||
                col < 0 || col >= board.getSize()) {
                std::cout << "Invalid input. Please enter two numbers between 1 and 3.\n";
            } else if (!board.isValidMove(row, col)) {
                std::cout << "That cell is already taken. Try again.\n";
            } else {
                board.makeMove(row, col, player->getSymbol());
                return;
            }
        }
    }

    void handleAIMove(AIPlayer* aiPlayer) {
        int row = -1;
        int col = -1;
        if (aiPlayer->getDifficulty() == EASY) {
            aiPlayer->getRandomMove(board, row, col);
        } else {
            aiPlayer->getBestMove(board, row, col);
        }
        board.makeMove(row, col, aiPlayer->getSymbol());
        std::cout << aiPlayer->getName() << " (" << aiPlayer->getSymbol()
                  << ") plays row " << (row + 1) << ", column " << (col + 1) << "\n";
    }

    bool checkGameEnd() {
        if (board.checkWin(currentPlayer->getSymbol())) {
            winner = currentPlayer;
            return true;
        } else if (board.isFull()) {
            winner = nullptr;
            return true;
        }
        return false;
    }

    void displayResult() const {
        if (winner == nullptr) {
            std::cout << "It's a draw!\n";
        } else if (dynamic_cast<const AIPlayer*>(winner) != nullptr) {
            std::cout << "Computer (O) wins! Better luck next time.\n";
        } else {
            std::cout << "Congratulations " << winner->getName()
                      << " (" << winner->getSymbol() << ") wins!\n";
        }
    }

    void reset() {
        board.reset();
        winner = nullptr;
        currentPlayer = player1;
    }
};

#ifdef RUN_TESTS

static Board buildBoard(const std::string& pattern) {
    Board b(3);
    int r = 0;
    int c = 0;
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        char ch = pattern[i];
        if (ch == '/') {
            ++r;
            c = 0;
        } else {
            if (ch == 'X' || ch == 'O') {
                b.makeMove(r, c, ch);
            }
            ++c;
        }
    }
    return b;
}

static const char* yesNo(bool value) {
    return value ? "YES" : "NO";
}

static const char* trueFalse(bool value) {
    return value ? "true" : "false";
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 9.1 Test 1 - Empty Board
    std::cout << "=== Test 1 - Empty Board ===\n";
    {
        Board b;
        std::cout << "Board size: " << b.getSize() << "\n";
        b.display();
    }

    // 9.2 Test 2 - Moves and Validation
    std::cout << "\n=== Test 2 - Moves and Validation ===\n";
    {
        Board b;
        std::cout << "makeMove(0,0,'X'): " << trueFalse(b.makeMove(0, 0, 'X')) << "\n";
        std::cout << "makeMove(0,0,'O'): " << trueFalse(b.makeMove(0, 0, 'O')) << " (occupied)\n";
        std::cout << "makeMove(3,0,'X'): " << trueFalse(b.makeMove(3, 0, 'X')) << " (out of range)\n";
        std::cout << "makeMove(-1,1,'X'): " << trueFalse(b.makeMove(-1, 1, 'X')) << " (out of range)\n";
        std::cout << "isValidMove(1,1): " << trueFalse(b.isValidMove(1, 1)) << "\n";
        std::cout << "isValidMove(0,0): " << trueFalse(b.isValidMove(0, 0)) << "\n";
        std::cout << "getCell(0,0): " << b.getCell(0, 0) << "\n";
        std::cout << "getCell(1,1) is empty: " << trueFalse(b.getCell(1, 1) == ' ') << "\n";
    }

    // 9.3 Test 3 - Win Detection
    std::cout << "\n=== Test 3 - Win Detection ===\n";
    {
        Board rowB = buildBoard("XXX/.../...");
        Board colB = buildBoard("X../X../X..");
        Board diagB = buildBoard("X../.X./..X");
        Board antiB = buildBoard("..X/.X./X..");
        Board twoB = buildBoard("XX./.../...");
        Board emptyB;

        std::cout << "Row win (XXX/.../...): X wins: " << yesNo(rowB.checkWin('X')) << "\n";
        std::cout << "Column win (X../X../X..): X wins: " << yesNo(colB.checkWin('X')) << "\n";
        std::cout << "Diagonal (X../.X./..X): X wins: " << yesNo(diagB.checkWin('X')) << "\n";
        std::cout << "Anti-diag (..X/.X./X..): X wins: " << yesNo(antiB.checkWin('X')) << "\n";
        std::cout << "Two in a row (XX./.../...): X wins: " << yesNo(twoB.checkWin('X')) << "\n";
        std::cout << "O on X's line (XXX/.../...): O wins: " << yesNo(rowB.checkWin('O')) << "\n";
        std::cout << "Empty board: X wins: " << yesNo(emptyB.checkWin('X')) << "\n";
        std::cout << "Empty board checkWin(' '): " << yesNo(emptyB.checkWin(' ')) << "\n";
    }

    // 9.4 Test 4 - Full Board and Draw
    std::cout << "\n=== Test 4 - Full Board and Draw ===\n";
    {
        Board drawB = buildBoard("XOX/XOO/OXX");
        std::cout << "isFull: " << yesNo(drawB.isFull()) << "\n";
        std::cout << "checkWin X: " << yesNo(drawB.checkWin('X')) << "\n";
        std::cout << "checkWin O: " << yesNo(drawB.checkWin('O')) << "\n";

        Board partialB = buildBoard("XOX/XOO/OX.");
        std::cout << "Partial board (8 cells filled) isFull: " << yesNo(partialB.isFull()) << "\n";
    }

    // 9.5 Test 5 - Reset
    std::cout << "\n=== Test 5 - Reset ===\n";
    {
        Board b = buildBoard("XOX/XOO/OXX");
        b.reset();
        std::cout << "After reset isFull: " << yesNo(b.isFull()) << "\n";
        std::cout << "After reset getCell(0,0) is empty: " << trueFalse(b.getCell(0, 0) == ' ') << "\n";
        std::cout << "makeMove(0,0,'O') after reset: " << trueFalse(b.makeMove(0, 0, 'O')) << "\n";
        std::cout << "Board size after reset: " << b.getSize() << "\n";
    }

    // 9.6 Test 6 - Player Accessors
    std::cout << "\n=== Test 6 - Player Accessors ===\n";
    {
        HumanPlayer p("Alice", 'X');
        std::cout << "Name: " << p.getName() << "\n";
        std::cout << "Symbol: " << p.getSymbol() << "\n";
        p.setName("Bob");
        std::cout << "After setName(\"Bob\"): " << p.getName() << "\n";
        std::cout << "Symbol still: " << p.getSymbol() << "\n";
    }

    // 9.7 Test 7 - Easy AI
    std::cout << "\n=== Test 7 - Easy AI ===\n";
    {
        AIPlayer easyAI("Computer", 'O', EASY);
        Board oneEmpty = buildBoard("XOX/O.X/OXO");
        bool alwaysCenter = true;
        for (int i = 0; i < 50; ++i) {
            int r = -1;
            int c = -1;
            easyAI.getRandomMove(oneEmpty, r, c);
            if (r != 1 || c != 1) {
                alwaysCenter = false;
            }
        }
        std::cout << "Easy AI, one empty cell (row 2, col 2), 50 runs: "
                  << (alwaysCenter ? "always row 2, col 2" : "FAILED") << "\n";

        int illegalMoves = 0;
        for (int t = 0; t < 200; ++t) {
            Board rb;
            int prefill = std::rand() % 9; // 0..8 filled cells, so at least 1 empty
            for (int k = 0; k < prefill; ++k) {
                int pr = std::rand() % 3;
                int pc = std::rand() % 3;
                rb.makeMove(pr, pc, (k % 2 == 0) ? 'X' : 'O');
            }
            int r = -1;
            int c = -1;
            easyAI.getRandomMove(rb, r, c);
            if (!rb.isValidMove(r, c)) {
                ++illegalMoves;
            }
        }
        std::cout << "Easy AI illegal moves over 200 random boards: " << illegalMoves << "\n";
    }

    // 9.8 Test 8 - Hard AI Takes the Win
    std::cout << "\n=== Test 8 - Hard AI Takes the Win ===\n";
    {
        Board b = buildBoard("XX./OO./...");
        AIPlayer hardAI("Computer", 'X', HARD);
        int r = -1;
        int c = -1;
        hardAI.getBestMove(b, r, c);
        std::cout << "Hard AI (X) best move: row " << (r + 1) << ", col " << (c + 1) << "\n";
    }

    // 9.9 Test 9 - Hard AI Blocks
    std::cout << "\n=== Test 9 - Hard AI Blocks ===\n";
    {
        Board b = buildBoard("XX./.O./...");
        AIPlayer hardAI("Computer", 'O', HARD);
        int r = -1;
        int c = -1;
        hardAI.getBestMove(b, r, c);
        std::cout << "Hard AI (O) best move: row " << (r + 1) << ", col " << (c + 1) << "\n";
    }

    // 9.10 Test 10 - Hard AI on an Empty Board
    std::cout << "\n=== Test 10 - Hard AI on an Empty Board ===\n";
    {
        Board b;
        AIPlayer hardAI("Computer", 'X', HARD);
        int r = -1;
        int c = -1;
        hardAI.getBestMove(b, r, c);
        std::cout << "Hard AI (X) best move: row " << (r + 1) << ", col " << (c + 1) << "\n";
    }

    // 9.11 Test 11 - evaluateBoard
    std::cout << "\n=== Test 11 - evaluateBoard ===\n";
    {
        Board xWin = buildBoard("XXX/OO./...");
        Board drawB = buildBoard("XOX/XOO/OXX");
        Board inProg = buildBoard("X../.O./...");
        AIPlayer aiX("AI-X", 'X', HARD);
        AIPlayer aiO("AI-O", 'O', HARD);

        int s1 = aiX.evaluateBoard(xWin);
        int s2 = aiO.evaluateBoard(xWin);
        int s3 = aiX.evaluateBoard(drawB);
        int s4 = aiX.evaluateBoard(inProg);

        std::cout << "Board XXX/OO./..., AI is X: " << (s1 > 0 ? "+" : "") << s1 << "\n";
        std::cout << "Board XXX/OO./..., AI is O: " << (s2 > 0 ? "+" : "") << s2 << "\n";
        std::cout << "Board XOX/XOO/OXX (draw): " << s3 << "\n";
        std::cout << "Board X../.O./... (in progress): " << s4 << "\n";
    }

    // 9.12 Test 12 - getBestMove Leaves the Board Untouched
    std::cout << "\n=== Test 12 - getBestMove Leaves the Board Untouched ===\n";
    {
        Board b = buildBoard("X../.O./..X");
        Board before = b;
        AIPlayer hardAI("Computer", 'O', HARD);
        int r = -1;
        int c = -1;
        hardAI.getBestMove(b, r, c);

        bool unchanged = true;
        for (int i = 0; i < b.getSize(); ++i) {
            for (int j = 0; j < b.getSize(); ++j) {
                if (b.getCell(i, j) != before.getCell(i, j)) {
                    unchanged = false;
                }
            }
        }
        std::cout << "Board unchanged after getBestMove: " << yesNo(unchanged) << "\n";
    }

    // 9.13 Test 13 - Self-Play
    std::cout << "\n=== Test 13 - Self-Play ===\n";
    {
        // Hard AI vs Hard AI
        Board b;
        AIPlayer hardX("HardX", 'X', HARD);
        AIPlayer hardO("HardO", 'O', HARD);
        bool xTurn = true;
        std::string outcome = "DRAW";
        while (true) {
            int r = -1;
            int c = -1;
            if (xTurn) {
                hardX.getBestMove(b, r, c);
                b.makeMove(r, c, 'X');
                if (b.checkWin('X')) {
                    outcome = "X WINS";
                    break;
                }
            } else {
                hardO.getBestMove(b, r, c);
                b.makeMove(r, c, 'O');
                if (b.checkWin('O')) {
                    outcome = "O WINS";
                    break;
                }
            }
            if (b.isFull()) {
                outcome = "DRAW";
                break;
            }
            xTurn = !xTurn;
        }
        std::cout << "Hard AI vs Hard AI: " << outcome << "\n";

        // Hard AI vs Easy AI (200 games; alternate who goes first)
        int hardLosses = 0;
        for (int g = 0; g < 200; ++g) {
            Board gb;
            bool hardIsX = (g % 2 == 0);
            AIPlayer hardAI("Hard", hardIsX ? 'X' : 'O', HARD);
            AIPlayer easyAI("Easy", hardIsX ? 'O' : 'X', EASY);

            bool turnIsX = true;
            while (true) {
                int r = -1;
                int c = -1;
                bool hardMoves = (turnIsX == hardIsX);
                if (hardMoves) {
                    hardAI.getBestMove(gb, r, c);
                    gb.makeMove(r, c, hardAI.getSymbol());
                    if (gb.checkWin(hardAI.getSymbol())) {
                        break;
                    }
                } else {
                    easyAI.getRandomMove(gb, r, c);
                    gb.makeMove(r, c, easyAI.getSymbol());
                    if (gb.checkWin(easyAI.getSymbol())) {
                        ++hardLosses;
                        break;
                    }
                }
                if (gb.isFull()) {
                    break;
                }
                turnIsX = !turnIsX;
            }
        }
        std::cout << "Hard AI losses in 200 games vs Easy AI: " << hardLosses << "\n";
    }

    // 9.14 Test 14 - Scripted Player vs Player Session Note
    std::cout << "\n=== Test 14 - Scripted Player vs Player Session ===\n";
    std::cout << "Run normal executable with stdin: 1, Alice, Bob, 1 1, abc, 2 2, 1 1, 1 2, 3 3, 1 3, n, 4\n";

    return 0;
}

#else

int main() {
    Game game;
    game.start();
    return 0;
}

#endif
