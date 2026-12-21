// Homework 25, problem 4 -- solution: Strategies.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o game-of-strategies exercises/25/homework/solutions/04-game-of-strategies.cpp
// Run:     ./game-of-strategies

#include <iostream>
#include <random>

enum class Move { rock, paper, scissors };

Move winner_against(Move move) {
    switch (move) {
    case Move::rock:
        return Move::paper;
    case Move::paper:
        return Move::scissors;
    case Move::scissors:
        return Move::rock;
    }
    return Move::rock;
}

class Player {
public:
    virtual ~Player() = default;
    virtual Move choose() = 0;
    virtual void see(Move) {}  // called with the opponent's move
};

class AlwaysRock : public Player {
public:
    Move choose() override { return Move::rock; }
};

class Random : public Player {
public:
    Move choose() override { return static_cast<Move>(pick_(generator_)); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> pick_{0, 2};
};

// Plays what would have won the round before.
class BeatLast : public Player {
public:
    Move choose() override { return next_; }
    void see(Move move) override { next_ = winner_against(move); }

private:
    Move next_ = Move::paper;
};

void play(Player& a, Player& b, int rounds) {
    int wins_a = 0;
    int wins_b = 0;
    for (int i = 0; i < rounds; ++i) {
        Move move_a = a.choose();
        Move move_b = b.choose();
        if (move_a == winner_against(move_b)) {
            ++wins_a;
        } else if (move_b == winner_against(move_a)) {
            ++wins_b;
        }
        a.see(move_b);
        b.see(move_a);
    }
    std::cout << wins_a << " : " << wins_b << "\n";
}

int main() {
    AlwaysRock rock;
    Random random;
    BeatLast beat_last;
    play(rock, beat_last, 1000);
    play(random, beat_last, 1000);
    return 0;
}
