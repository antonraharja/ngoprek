// Homework 26, problem 4 -- solution: Grid.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grid exercises/26/homework/solutions/04-grid.cpp
// Run:     ./grid

#include <iostream>
#include <vector>

template <typename T>
class Grid {
public:
    Grid(int rows, int columns, const T& start)
        : rows_(rows), columns_(columns), cells_(rows * columns, start) {}

    T& at(int row, int column) { return cells_.at(index(row, column)); }
    const T& at(int row, int column) const { return cells_.at(index(row, column)); }

    int rows() const { return rows_; }
    int columns() const { return columns_; }

private:
    std::size_t index(int row, int column) const {
        if (column < 0 || column >= columns_) {
            return cells_.size();  // outside, so at() stops the program
        }
        return row * columns_ + column;
    }

    int rows_;
    int columns_;
    std::vector<T> cells_;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const Grid<T>& grid) {
    for (int row = 0; row < grid.rows(); ++row) {
        for (int column = 0; column < grid.columns(); ++column) {
            out << grid.at(row, column) << " ";
        }
        out << "\n";
    }
    return out;
}

int main() {
    Grid<char> map(2, 4, '.');
    map.at(1, 2) = '#';
    std::cout << map;

    Grid<int> counts(2, 2, 0);
    counts.at(0, 1) += 5;
    std::cout << counts;
    return 0;
}
