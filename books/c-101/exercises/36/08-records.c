// Chapter 36 example: records in a text file, one per line, with the
// fields separated by '|'. load_items reads each line with fgets and
// takes it apart with sscanf; a line that does not fit is reported on
// stderr with its line number and skipped. save_items writes the
// records back with fprintf in the same format.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o records exercises/36/08-records.c
// Run:     ./records

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20

struct item {
    char name[30];
    int quantity;
    double price;
};

// Reads up to capacity items from path into items and stores how many
// through count. Returns false when the file cannot be opened.
bool load_items(const char *path, struct item items[], size_t capacity, size_t *count) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int number = 0;
    *count = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        if (*count == capacity) {
            fprintf(stderr, "%s:%d: more than %zu items, the rest is skipped\n",
                    path, number, capacity);
            break;
        }
        struct item *it = &items[*count];
        if (sscanf(line, "%29[^|]|%d|%lf", it->name, &it->quantity, &it->price) != 3) {
            fprintf(stderr, "%s:%d: not name|quantity|price, skipped: %s\n",
                    path, number, line);
            continue;
        }
        (*count)++;
    }

    fclose(in);
    return true;
}

// Writes count items to path, one per line. Returns false when the file
// cannot be written.
bool save_items(const char *path, const struct item items[], size_t count) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%s|%d|%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    struct item items[MAX_ITEMS];
    size_t count = 0;

    if (!load_items("exercises/36/stock.txt", items, MAX_ITEMS, &count)) {
        return 1;
    }

    double total = 0.0;
    for (size_t i = 0; i < count; i++) {
        double value = items[i].quantity * items[i].price;
        printf("%-18s %3d x %5.2f = %6.2f\n",
               items[i].name, items[i].quantity, items[i].price, value);
        total += value;
    }
    printf("%zu items, total %.2f\n", count, total);

    items[0].quantity += 10;
    if (!save_items("stock-saved.txt", items, count)) {
        return 1;
    }
    printf("Saved to stock-saved.txt.\n");
    return 0;
}
