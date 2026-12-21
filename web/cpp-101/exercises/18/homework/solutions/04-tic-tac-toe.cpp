// Homework 18, problem 4 -- solution: Tic-tac-toe board.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tic-tac-toe exercises/18/homework/solutions/04-tic-tac-toe.cpp
// Run:     ./tic-tac-toe

#include <array>
#include <iostream>
#include <string>

class Board {
public:
    bool place(int row, int column, char mark) {
        if (row < 0 || row > 2 || column < 0 || column > 2) {
            return false;
        }
        char& cell = cells_[row * 3 + column];
        if (cell != empty) {
            return false;
        }
        cell = mark;
        return true;
    }

    // 'X' or 'O', or '.' when nobody has won.
    char winner() const {
        constexpr std::array<std::array<int, 3>, 8> lines = {{
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // columns
            {0, 4, 8}, {2, 4, 6},             // diagonals
        }};
        for (const auto& [a, b, c] : lines) {
            if (cells_[a] != empty && cells_[a] == cells_[b] && cells_[b] == cells_[c]) {
                return cells_[a];
            }
        }
        return empty;
    }

    void print() const {
        for (int row = 0; row < 3; ++row) {
            std::cout << cells_.substr(row * 3, 3) << "\n";
        }
    }

private:
    static constexpr char empty = '.';
    std::string cells_ = std::string(9, empty);
};

int main() {
    Board board;
    board.place(0, 0, 'X');
    board.place(1, 0, 'O');
    board.place(1, 1, 'X');
    std::cout << std::boolalpha << "taken square: " << board.place(1, 1, 'O') << "\n";
    board.place(2, 0, 'O');
    board.place(2, 2, 'X');
    board.print();
    std::cout << "winner: " << board.winner() << "\n";
    return 0;
}
