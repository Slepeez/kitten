#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUFFER_SIZE 128 * 1024

int copy_stream(FILE *input, const char *name) {
  static unsigned char buffer[BUFFER_SIZE];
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
int main(int argc, char *argv[]) {
  if (argc == 1) {
    return copy_stream(stdin, "stdin");
  }
  for (int i = 1; i < argc; i++) {
    const char *filename = argv[i];
    if (strcmp(filename, "-") == 0) {
      int result = copy_stream(stdin, "stdin");
      if (result != 0) {
        return result;
      }
      continue;
    }
    FILE *file = fopen(filename, "rb");
    if (!file) {
      fprintf(stderr, "kitten: Error opening %s \n", filename);
      return 1;
    }
    int result = copy_stream(file, filename);
    if(fclose(file) == EOF){
      fprintf(stderr, "kitten: Error closing %s \n", filename);
      return 1;
    }
    if (result != 0) {
     return result; 
    }
  }
  if (fflush(stdout) != 0) {
    fprintf(stderr, "kitten: Error flushing stdout \n");
    return 2;
  }
  return 0;
}
