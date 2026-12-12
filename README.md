# BrainFuck

## Usage

```sh
make
build/brainfuck [-std=27] <source.bf> <output>
```

`-std=27` selects BF-27, the default and currently the only supported
standard. An unsupported standard is an error. The option may appear before
or after the file arguments; use `--` before file names that begin with `-`.

## BF-27 Standard

The BrainFuck compiler implemented in this repository adheres to the BF-27 standard, which defines the behavior of the 8 original commands in the BrainFuck language.


### Original 8 Commands

The original 8 BrainFuck commands are as follows:

- `>`: Increment the data pointer.
- `<`: Decrement the data pointer.
- `+`: Increment the byte at the data pointer.
- `-`: Decrement the byte at the data pointer.
- `.`: Output the byte at the data pointer.
- `,`: Input a byte and store it at the data pointer.
- `[`: Jump forward past the matching `]` if the byte at the data pointer is zero.
- `]`: Jump backward to the matching `[` if the byte at the data pointer is nonzero.
