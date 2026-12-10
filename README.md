# kitten

A simple recreation of the Unix `cat` command, written in C. It copies one or more files to standard output. With no file arguments, it reads from standard input. The special file operand `-` also reads from standard input, including when it appears between file names.

The program does not currently implement command-line options. Arguments other than the special operand `-` are treated as file names.

This is a personal study project, not professional software and not intended to replace the `cat` command people already use.

## Requirements

- GCC
- Make

## Build

From the project directory, compile the program with:

```sh
make
```

This creates the `kitten` executable in the project directory.

## Test it

The following commands create sample files and compare the program's output with expected content. They use the standard `diff` utility:

```sh
printf 'First file\n' > test-input.txt
printf 'Second file\n' > test-input-2.txt
printf 'From standard input\n' > test-stdin.txt
printf 'First file\nSecond file\n' > kitten-test-expected.txt

# Copy one file.
./kitten test-input.txt | diff -u test-input.txt -

# Copy multiple files in order.
./kitten test-input.txt test-input-2.txt | diff -u kitten-test-expected.txt -

# With no file arguments, read from standard input.
./kitten < test-stdin.txt | diff -u test-stdin.txt -

# The special operand - reads standard input between the two files.
printf 'First file\nFrom standard input\nSecond file\n' > kitten-test-expected.txt
./kitten test-input.txt - test-input-2.txt < test-stdin.txt | diff -u kitten-test-expected.txt -
```

Each comparison should produce no output when it succeeds. Remove the executable and sample files when finished:

```sh
make clean
rm -f test-input.txt test-input-2.txt test-stdin.txt kitten-test-expected.txt
```

## Possible future direction

If command-line options are added, the first step would be to consider options from the Unix/BSD era and choose a historical baseline. GNU-specific options may be considered afterward. Supporting GNU `cat` options or full compatibility is not a current goal.

## License

Distributed under the [MIT License](LICENSE).
