// Homework 36, problem 4: Grades with bad lines.
//
// exercises/36/homework/grades.txt holds one record per line:
//   name|score
// where the name is 1 to 19 characters and the score a whole number
// from 0 to 100, with nothing after it. Some lines break these rules.
// Read the file with fgets and sscanf. Print every good record, then
// the count and the average. Report every bad line on stderr with its
// line number and the line itself, and go on with the next one. In the
// terminal the two kinds of lines come in the order they happen:
//   Ana       82
//   Budi      75
//   exercises/36/homework/grades.txt:3: skipped: Keiko 91
//   exercises/36/homework/grades.txt:4: skipped: Mei|
//   Rina      68
//   exercises/36/homework/grades.txt:6: skipped: |77
//   exercises/36/homework/grades.txt:7: skipped: Dewi|abc
//   Tono      88
//   exercises/36/homework/grades.txt:9: skipped: Sari|95 points
//   exercises/36/homework/grades.txt:10: skipped: Joko|105
//   Lina      90
//   5 grades, average 80.6
// Run it with 2> /dev/null too: only the good records remain.
// Hint: "%19[^|]|%d %c" reads one more non-space character after the
// score, if there is one. A good line gives sscanf exactly 2 values.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grades exercises/36/homework/04-grades.c
// Run:     ./grades

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/homework/grades.txt";

    // TODO: open path and check for NULL. Read each line, strip "\r\n",
    // and parse it. Print the good records as they come; report the bad
    // ones on stderr. Close the file, then print the count and the
    // average (only when there is at least one grade).
    printf("Reading %s\n", path);
    return 0;
}
