# kitten

A simple recreation of the Unix `cat` command, written in C. It copies one or more files to standard output, in order, without adding separators. If no filenames are given, it copies standard input instead.

There is no option parsing: every command-line argument is treated as a filename. In particular, `-` is not a special name for standard input.

This is a personal study project. It is not professional software and is not intended to replace the `cat` command people already use.

## Requirements

- GCC
- Make

The examples that compare output also use `diff`.

## Build

From the project directory, compile the program with:

```sh
make
```

This creates the `kitten` executable in the project directory.

## Try it

Create sample files and an expected result:

```sh
printf 'Hello from kitten!\n' > test-input.txt
printf 'This is another file.\n' > test-input-2.txt
printf 'Hello from kitten!\nThis is another file.\n' > test-expected.txt

./kitten test-input.txt
```

Print multiple files in order, then compare the result:

```sh
./kitten test-input.txt test-input-2.txt | diff -u test-expected.txt -
```

With no filenames, read from standard input:

```sh
./kitten < test-input.txt | diff -u test-input.txt -
```

If a comparison succeeds, `diff` produces no output and exits successfully.

Remove the executable and sample files when finished:

```sh
make clean
rm -f test-input.txt test-input-2.txt test-expected.txt
```

## Roadmap

1. Choose a Unix/BSD-era `cat` baseline and implement its options first.
2. Consider options from other Unix/BSD variants after that.
3. Only later, consider GNU `cat` options. GNU flags are not a current goal, and full GNU compatibility is not promised.

## License

Distributed under the [MIT License](LICENSE).
