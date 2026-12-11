// Chapter 25 example: the second source file that includes score.h.

#include "score.h"

void add_score(int score) {
    if (score > high_score) {
        high_score = score;
    }
    print_score(score);
}
