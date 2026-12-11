// Homework 28, problem 2: File extension.
//
// Write
//   const char *extension(const char *filename)
// that returns a pointer to the text after the last '.' of the name.
// When there is no '.', or the only '.' is the first character (a
// hidden file such as .bashrc), return a pointer to the '\0' at the end
// of filename, so the caller gets an empty string, never NULL. Output:
//   notes.txt -> [txt]
//   archive.tar.gz -> [gz]
//   README -> []
//   .bashrc -> []
//   photo. -> []
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o extension exercises/28/homework/02-extension.c
// Run:     ./extension

#include <stdio.h>
#include <string.h>

// TODO: write extension here.

int main(void) {
    const char *files[] = {"notes.txt", "archive.tar.gz", "README", ".bashrc", "photo."};
    size_t count = sizeof(files) / sizeof(files[0]);

    for (size_t i = 0; i < count; i++) {
        // TODO: print the extension instead of TODO.
        printf("%s -> [TODO]\n", files[i]);
    }
    return 0;
}
