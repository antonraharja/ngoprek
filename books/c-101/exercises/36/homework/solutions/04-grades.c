// Homework 36, problem 4 -- solution.
//
// Each line is read with fgets and checked by one sscanf call. The
// format "%19[^|]|%d %c" asks for a name of up to 19 characters that
// are not '|', a '|', a number, and then, after any spaces, one more
// character. A good line stops after the number, so sscanf returns 2.
// "Sari|95 points" returns 3, because 'p' was read; "Mei|" returns 1,
// because no number follows; "|77" returns 0, because %[ needs at least
// one character. The range is checked after sscanf succeeded. Bad
// lines go to stderr, so the results on stdout stay clean.

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/homework/grades.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    int count = 0;
    long long total = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;

        char name[20] = "";
        int score = 0;
        char extra = '\0';
        if (sscanf(line, "%19[^|]|%d %c", name, &score, &extra) != 2
                || score < 0 || score > 100) {
            fprintf(stderr, "%s:%d: skipped: %s\n", path, number, line);
            continue;
        }
        printf("%-8s %3d\n", name, score);
        count++;
        total += score;
    }
    fclose(in);

    if (count > 0) {
        printf("%d grades, average %.1f\n", count, (double) total / count);
    } else {
        printf("No grades.\n");
    }
    return 0;
}
