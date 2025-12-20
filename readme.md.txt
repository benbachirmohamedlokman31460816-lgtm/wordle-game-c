# Wordle Solver in C

## Description
This project implements the Wordle game and an automated Wordle solver in C.
The solver attempts to guess a hidden 5-letter word in a maximum of 6 attempts
using feedback from previous guesses.

# Features
- Command-line Wordle game
- Dictionary-based word validation
- Automated Wordle solver
- Feedback handling (Green, Yellow, Gray)
- Maximum of 6 attempts

### Files
- main.c : Main program and solver logic
- words.txt : Dictionary of valid 5-letter words

### Compilation
Compile the project using GCC:

```bash
gcc main.c -o wordle



Run the program with
./wordle


example of output :
Attempt 1: diode -> XXXXY
Attempt 2: abbey -> XXXGX
Attempt 3: cheek -> YXYGX
Attempt 4: excel -> GGGGG
Solved in 4 attempts


