# y86disassembler.
C program that disassembles Y86-64 machine code from a text file into readable assembly instructions
 It reads lines of Y86-64 machine code as hex text, decodes each instruction and prints the matching assembly. It was built for my university computer systems coursework, which had three tasks. This repo covers Task 1,2 and 3 where we decode binary patterns in task 1 and task 2. Task 3 is capable of decoding entire binary programs .

## How it works
1. Reads the input file line by line. The default is `test1.txt`, or you can pass a file name as an argument.
2. Converts each line of hex into raw bytes.
3. Splits the second byte into its two register nibbles with bit shifting and masking.
4. Switches on the opcode to pick the instruction and print it.
5. Rebuilds 64-bit immediates, displacements and jump or call addresses from 8 little-endian bytes.

## Supported instructions
- **Control:** `halt`, `nop`, `ret`
- **Moves:** `rrmovq`, `irmovq`, `rmmovq`, `mrmovq`
- **Conditional moves:** `cmovle`, `cmovl`, `cmove`, `cmovne`, `cmovge`, `cmovg`
- **Arithmetic and logic:** `addq`, `subq`, `andq`, `xorq`
- **Jumps and calls:** `jmp`, `jle`, `jl`, `je`, `jne`, `jge`, `jg`, `call`
- **Stack:** `pushq`, `popq`

Any opcode that isn't recognised prints `TODO: undisassembled opcode`.

## Concepts demonstrated
Bitwise operations, fixed-width integer types (`uint64_t`, `int64_t`), `PRId64` and `PRIu64` format macros, a register lookup table, file I/O, and error checking for the input file.

## Test files
Three test programs are included, one for each coursework task:

| File | Used for | Notes |
|---|---|---|
| `prog1.txt` | Task 1 | Simpler test program |
| `prog2.txt` | Task 2 | Simpler test program |
| `prog3.txt` | Task 3 | Most complex program, and the one that works for Task 3 |

`prog3.txt` is the most complicated of the three, so it makes the best test of the whole program. You can run any of them by passing the file name as an argument:

```bash
./y86disasm prog3.txt
```

If you don't give a file name, the program defaults to `test1.txt`.

Because the code in this repo is only Task 1, the README may suggest that the other tasks are included too. To avoid that, change the intro line to: *"This repo contains my Task 1 code (the disassembler). Test programs for all three tasks are included."*



## Build and run
```bash
gcc -o y86disasm y86disasm-task1.c
./y86disasm test1.txt
```

## Example
```
Input:  30F20A00000000000000
Output: irmovq $10, %rdx
```
Author:
Ayan Hassan 
Linked in :linkedin.com/in/ayan-hassan-kango-173899257 
Github:github.com/AyanHK

