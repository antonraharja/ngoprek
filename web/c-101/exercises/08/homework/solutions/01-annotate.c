// Prints the status lines for one player at the start of a round.
// Used to check the layout of the scoreboard by eye.

#include <stdio.h>

int main(void) {
    printf("Player: Keiko\n"); // the scoreboard only tracks one player for now
    // Three lives, as in the arcade version this game copies.
    printf("Lives: 3\n");
    printf("Score: 0\n"); // the score is not carried over between rounds
    return 0;
}
