// Homework 23, challenge -- solution.
//
// names[i] and scores[i] belong together, so the sort swaps both at the
// same index. Names are swapped through a temporary char array with
// snprintf, because arrays cannot be assigned with =. The swap is
// skipped when best == i: snprintf must not copy a string onto itself.

#include <stdbool.h>
#include <stdio.h>

// a and b are rows of a char [][20] array, so both hold 20 chars, like temp.
void swap_names(char a[], char b[]) {
    char temp[20] = "";
    snprintf(temp, sizeof(temp), "%s", a);
    snprintf(a, sizeof(temp), "%s", b);
    snprintf(b, sizeof(temp), "%s", temp);
}

int main(void) {
    char names[5][20] = {""};
    int scores[5] = {0};
    const size_t CAPACITY = sizeof(scores) / sizeof(scores[0]);
    size_t count = 0;
    char line[50] = "";

    while (true) {
        if (count == CAPACITY) {
            puts("List is full.");
            break;
        }
        printf("Name and score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }
        if (sscanf(line, "%19s %d", names[count], &scores[count]) != 2) {
            puts("Skipped.");
            continue;
        }
        count++;
    }

    if (count == 0) {
        puts("No players.");
        return 0;
    }

    // Selection sort, highest first, on both arrays.
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;
        for (size_t j = i + 1; j < count; j++) {
            if (scores[j] > scores[best]) {
                best = j;
            }
        }

        if (best != i) {
            int temp_score = scores[i];
            scores[i] = scores[best];
            scores[best] = temp_score;

            swap_names(names[i], names[best]);
        }
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s %d\n", i + 1, names[i], scores[i]);
    }
    return 0;
}
