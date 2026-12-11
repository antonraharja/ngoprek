// To-do Tool -- the read_line module's header: read_line of Chapter 36,
// with the result enum of Chapter 38, so a caller can tell the end of
// the file from a memory failure.

#ifndef READ_LINE_H
#define READ_LINE_H

#include <stdio.h>

enum read_result {
    READ_OK,
    READ_END,               // no more lines, or a read error: check ferror
    READ_NO_MEMORY,
    READ_RESULT_COUNT
};

// Reads the next line from in, of any length, without its "\n" or
// "\r\n", into a new block and stores its address in *line. Returns
// READ_OK, or why there is no line; then *line is left unchanged. The
// caller must free the line.
enum read_result read_line(FILE *in, char **line);

#endif
