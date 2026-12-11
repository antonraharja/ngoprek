// Homework 24, problem 3: Remove the global.
//
// This program works, but every function reads and changes the global
// variable lives. Rewrite it without any global variable: lives
// becomes a local variable of main, each function gets it as a
// parameter, and a function that changes it returns the new value.
// The output must stay exactly the same:
//   Lives: 3
//   Hit!
//   Hit!
//   Lives: 1
//   Extra life!
//   Lives: 2
//   Game over: 0
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o remove-global exercises/24/homework/03-remove-global.c
// Run:     ./remove-global

#include <stdbool.h>
#include <stdio.h>

// TODO: remove this global variable and change the functions below.
int lives = 3;

void lose_life(void) {
    puts("Hit!");
    lives--;
}

void gain_life(void) {
    puts("Extra life!");
    lives++;
}

void print_lives(void) {
    printf("Lives: %d\n", lives);
}

bool is_game_over(void) {
    return lives <= 0;
}

int main(void) {
    print_lives();
    lose_life();
    lose_life();
    print_lives();
    gain_life();
    print_lives();
    printf("Game over: %d\n", is_game_over());
    return 0;
}
