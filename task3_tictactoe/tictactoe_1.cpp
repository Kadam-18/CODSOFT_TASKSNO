#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

struct GameState {
    std::vector<char> board;
    char human = 'X';
    char ai = 'O';
    bool vs_ai = true;
};

void printBoard(const std::vector<char>& b) {
    std::cout << "\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << " ";
        for (int c = 0; c < 3; ++c) {
            int idx = r * 3 + c;
            char cell = (b[idx] == ' ') ? static_cast<char>('1' + idx) : b[idx];
            std::cout << cell;
            if (c < 2) std::cout << " | ";
        }
        std::cout << "\n";
        if (r < 2) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

char checkWinner(const std::vector<char>& b) {
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (const auto& l : lines) {
        if (b[l[0]] != ' ' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) {
            return b[l[0]];
        }
    }
    return ' ';
}

bool isBoardFull(const std::vector<char>& b) {
    return std::none_of(b.begin(), b.end(), [](char ch) { return ch == ' '; });
}

int minimax(std::vector<char>& b, int depth, bool is_ai_turn, char ai, char human) {
    char winner = checkWinner(b);
    if (winner == ai) return 10 - depth;
    if (winner == human) return depth - 10;
    if (isBoardFull(b)) return 0;

    if (is_ai_turn) {
        int best = -1000;
        for (int i = 0; i < 9; ++i) {
            if (b[i] == ' ') {
                b[i] = ai;
                best = std::max(best, minimax(b, depth + 1, false, ai, human));
                b[i] = ' ';
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; ++i) {
            if (b[i] == ' ') {
                b[i] = human;
                best = std::min(best, minimax(b, depth + 1, true, ai, human));
                b[i] = ' ';
            }
        }
        return best;
    }
}

int bestAiMove(std::vector<char> b, char ai, char human) {
    int best_score = -1000;
    int move = -1;
    for (int i = 0; i < 9; ++i) {
        if (b[i] == ' ') {
            b[i] = ai;
            int score = minimax(b, 0, false, ai, human);
            b[i] = ' ';
            if (score > best_score) {
                best_score = score;
                move = i;
            }
        }
    }
    return move;
}

int readMove(const std::vector<char>& b, char player) {
    while (true) {
        std::cout << "Player " << player << ", choose cell (1-9): ";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number 1-9.\n";
            continue;
        }
        if (choice < 1 || choice > 9 || b[choice - 1] != ' ') {
            std::cout << "Cell unavailable. Try again.\n";
            continue;
        }
        return choice - 1;
    }
}

int main() {
    GameState game{std::vector<char>(9, ' '), 'X', 'O', true};
    int mode = 1;
    std::cout << "1. Vs Unbeatable AI (Minimax)\n2. Two Players\nMode: ";
    if (std::cin >> mode && mode == 2) game.vs_ai = false;

    char turn = game.human;
    while (true) {
        printBoard(game.board);
        int move = (game.vs_ai && turn == game.ai)
                       ? bestAiMove(game.board, game.ai, game.human)
                       : readMove(game.board, turn);
        game.board[move] = turn;

        char winner = checkWinner(game.board);
        if (winner != ' ') {
            printBoard(game.board);
            std::cout << "Winner: " << winner << "\n";
            break;
        }
        if (isBoardFull(game.board)) {
            printBoard(game.board);
            std::cout << "Match ended in a draw.\n";
            break;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
    return 0;
}