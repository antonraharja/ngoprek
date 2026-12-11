// Part 3 mini-project: Character Sheet -- finished version.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sheet projects/02-character-sheet/finished.c
// Run:     .\sheet.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char class_name[50] = "";
    char line[50] = "";

    // Questions. Text answers keep their spaces; the newline is removed.
    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Class: ");
    fgets(class_name, sizeof class_name, stdin);
    class_name[strcspn(class_name, "\n")] = '\0';

    // Numbers: read the line, then convert it. One buffer serves all three.
    printf("Level: ");
    fgets(line, sizeof line, stdin);
    int level = atoi(line);

    printf("HP:    ");
    fgets(line, sizeof line, stdin);
    int hp = atoi(line);

    printf("MP:    ");
    fgets(line, sizeof line, stdin);
    int mp = atoi(line);

    // Derived values.
    int power = hp + mp * 2 + level * 10;
    double hp_per_level = (double) hp / level;

    // Room for the longest name (49), " the " (5), the longest class (49)
    // and the '\0' at the end: 104 characters.
    char title[104] = "";
    snprintf(title, sizeof title, "%s the %s", name, class_name);

    // Every row is 38 characters: "| " + 35 + "|", or "| " + 10 + 25 + "|".
    puts("");
    puts("+------------------------------------+");
    printf("| %-35s|\n", "CHARACTER SHEET");
    puts("+------------------------------------+");
    printf("| %-35s|\n", title);
    puts("+------------------------------------+");
    printf("| Name    : %-25s|\n", name);
    printf("| Class   : %-25s|\n", class_name);
    printf("| Level   : %-25d|\n", level);
    printf("| HP      : %-25d|\n", hp);
    printf("| MP      : %-25d|\n", mp);
    puts("+------------------------------------+");
    printf("| Power   : %-25d|\n", power);
    printf("| HP/level: %-25.1f|\n", hp_per_level);
    puts("+------------------------------------+");
    return 0;
}
