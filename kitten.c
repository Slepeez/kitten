#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUFFER_SIZE 128 * 1024

int copy_stream(FILE *input, const char *name) {
  static char buffer[BUFFER_SIZE];
  for (;;) {
    size_t bytes_read = fread(buffer, 1, sizeof(buffer), input);
    if (bytes_read > 0) {
      size_t bytes_written = fwrite(buffer, 1, bytes_read, stdout);
      if (bytes_read != bytes_written) {
        fprintf(stderr, "kitten: Error writing to stdout \n");
        return 2;
      }
    }
    if (ferror(input)) {
      fprintf(stderr, "kitten: Error reading from %s \n", name);
      return 1;
    }
    if (feof(input)) {
      return 0;
    }
  }
}
