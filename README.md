# BrainFuck

## BF-27 Standard

The BrainFuck interpreter implemented in this repository adheres to the BF-27 standard, which defines the behavior of the 27 commands in the BrainFuck language.

### Commands

The 27 commands include the original 8 BrainFuck commands (`>`, `<`, `+`, `-`, `.`, `,`, `[`, `]`) as well as additional commands defined by the BF-27 standard to extend the language's functionality.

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

The additional commands defined by the BF-27 standard extend the functionality of the BrainFuck language. These commands provide more control over the data pointer, memory manipulation, and input/output operations.

### Additional Commands

The interpreter implements 5 additional commands beyond the original 8 BrainFuck commands:

- `@`: Exit the program immediately.
- `#`: Output the integer value of the byte at the data pointer.
- `?`: Set the byte at the data pointer to zero.
- `!`: Exit the program with a failure status.
- `j` followed immediately by a nonnegative decimal number: Move the data pointer forward by that many cells (for example `j23`). A missing number or a jump outside the tape is an error.
- `h` followed immediately by a nonnegative decimal number: Move the data pointer backward by that many cells (for example, `h5`). A missing number or a jump outside the tape is an error.
