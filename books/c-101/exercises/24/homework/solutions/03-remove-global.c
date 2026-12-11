// Homework 24, problem 3 -- solution.
//
// lives is a local variable of main. Functions that only read it take
// it as a parameter; functions that change it also return the new
// value, and main stores it. Every change to lives is now visible in
// main as an assignment.

#include <stdbool.h>
#include <stdio.h>

int lose_life(int lives) {
    puts("Hit!");
    return lives - 1;
}

int gain_life(int lives) {
    puts("Extra life!");
    return lives + 1;
}

void print_lives(int lives) {
    printf("Lives: %d\n", lives);
}

bool is_game_over(int lives) {
    return lives <= 0;
}

int main(void) {
    int lives = 3;

    print_lives(lives);
    lives = lose_life(lives);
    lives = lose_life(lives);
    print_lives(lives);
    lives = gain_life(lives);
    print_lives(lives);
    printf("Game over: %d\n", is_game_over(lives));
    return 0;
}
