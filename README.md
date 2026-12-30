# Smart Quiz System (C++ File Handling)

A console-based C++ quiz project demonstrating file input/output, structures, vectors, functions, loops, validation, and score calculation.

## Features
- Student name input
- Multiple-choice questions loaded from `questions.txt`
- Input validation for A/B/C/D answers
- Automatic score and percentage calculation
- Results appended to `results.txt`
- Menu to start a quiz, view results, or exit

## Requirements
- A C++ compiler supporting C++11 or later (for example, g++, MinGW, or a compatible IDE)

## Compile and run

With g++:

```bash
g++ main.cpp -o smart_quiz
./smart_quiz
```

On Windows Command Prompt:

```bat
g++ main.cpp -o smart_quiz.exe
smart_quiz.exe
```

Keep `main.cpp` and `questions.txt` in the current working directory when running the program.

## Add questions

Each non-comment line in `questions.txt` must have six fields separated by `|`:

```text
Question text|Option A|Option B|Option C|Option D|Correct letter
```

The correct letter must be `A`, `B`, `C`, or `D`. Do not use `|` inside the question or options. Lines beginning with `#` are comments.

## File handling used
- `ifstream` reads the question bank and saved results.
- `ofstream` with `ios::app` appends results without overwriting previous records.
- `results.txt` is created automatically when the first result is saved.

## Main C++ concepts
- `struct`
- `vector`
- Functions
- `if/else` and loops
- String processing
- File handling
- Basic input validation
