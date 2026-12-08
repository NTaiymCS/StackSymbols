# Stack Symbols Checker

A small C program that checks whether brackets and other paired symbols are balanced in a line of input.

It uses a dynamically growing stack for opening symbols. When it finds a closing symbol that does not match, it reports the position and the symbol it expected.

## Symbols checked

- Parentheses: `()`
- Braces: `{}`
- Brackets: `[]`
- Angle brackets: `<>`

## Build

```bash
gcc -std=c11 -Wall -Wextra -pedantic ntaiym4proj2.c.c -o stack-symbols
```

## Run

```bash
./stack-symbols
```

Enter a line to check. Enter `q` or `Q` to quit.