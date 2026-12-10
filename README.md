# kitten

A simple recreation of the Unix `cat` command, written in C. It can copy one or more files to standard output and read from standard input. It does not currently support command-line flags.

This is a personal study project, not professional software and not a replacement for the `cat` command people already use.

## Requirements

- GCC
- Make

## Build

From the project directory, compile the program with:

```sh
make
```

This creates the `kitten` executable in the project directory.

## Try it

Create a couple of sample files and print one:

```sh
printf 'Hello from kitten!\n' > test-input.txt
printf 'This is another file.\n' > test-input-2.txt

./kitten test-input.txt
```

Print multiple files in order:

```sh
./kitten test-input.txt test-input-2.txt
```

Read from standard input:

```sh
printf 'Hello from standard input!\n' | ./kitten
```

Use `-` to read standard input between files:

```sh
./kitten test-input.txt - test-input-2.txt < test-input.txt
```

Compare the output with the original file:

```sh
./kitten test-input.txt | diff -u test-input.txt -
```

If there is no difference, `diff` produces no output.

Remove the executable and sample files when finished:

```sh
make clean
rm -f test-input.txt test-input-2.txt
```

## Roadmap

1. Add classic Unix-era options first, starting with `-u` for unbuffered output (currently enabled by default).
2. Consider other options from a chosen historical Unix baseline, such as line numbering where applicable.
3. Consider GNU-specific options later; full GNU `cat` compatibility is not a current goal.

## License

Distributed under the [MIT License](LICENSE).
