# PREPROCESSOR – C Source Code Preprocessing Tool

## 1. Project Overview

The **C Preprocessor** is a command-line application developed using the C programming language. It performs basic preprocessing operations on C source files before compilation.

The tool reads a C source file, performs preprocessing operations, and generates an output file with the `.i` extension.

The project is developed using modular programming, with separate source files for each preprocessing operation.

## 2. Project Objectives

- To understand the working principles of the C preprocessor.
- To implement comment removal from C source code.
- To implement user-defined header file inclusion.
- To implement object-like and function-like macro substitution.
- To understand file handling and modular programming in C.
- To generate a preprocessed output file with the `.i` extension.

## 3. Features

### 3.1 Comment Removal
- Removes single-line comments (`//`).
- Removes multi-line comments (`/* ... */`).
- Preserves comment-like characters inside string and character literals.

### 3.2 File Inclusion
- Supports inclusion of user-defined header files using double quotes.
- Copies the contents of the included header file into the output.
- Preserves system header directives such as `#include <stdio.h>`.

### 3.3 Macro Substitution
- Supports object-like macros.
- Supports function-like macros.
- Supports function-like macros with multiple parameters.
- Avoids replacing macro names inside string and character literals.

### 3.4 Output Generation
- Generates a preprocessed output file with the `.i` extension.
- Saves the output in the same directory as the input file.

## 4. Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Editor:** Visual Studio Code
- **Build Tool:** Makefile
- **Platform:** macOS / Linux

## 5. Project Folder Structure

```text
PREPROCESSOR/
│
├── include/
│   └── preprocessor.h
│
├── src/
│   ├── main.c
│   ├── comment_removal.c
│   ├── file_inclusion.c
│   ├── macro_substitution.c
│   └── Makefile
│
├── test/
│   ├── inputfile.c
│   └── myheader.h
│
├── .gitignore
└── README.md
```

## 6. Compilation Instructions

### Step 1: Clone the repository

```bash
git clone https://github.com/T2306-2004/PREPROCESSOR.git
```

### Step 2: Enter the project directory

```bash
cd PREPROCESSOR
```

### Step 3: Enter the source directory

```bash
cd src
```

### Step 4: Compile the project

```bash
make
```

### Step 5: Clean generated object files and executable

```bash
make clean
```

## 7. Execution Instructions

Run the preprocessor by providing the input C file as a command-line argument.

From the `src` directory, execute:

```bash
./mypreprocessor ../test/inputfile.c
```

After successful execution, the program displays:

```text
Preprocessing completed!
Output file: ../test/inputfile.i
```

The preprocessed output is generated as:

```text
test/inputfile.i
```

## 8. Sample Input

Example C source code:

```c
#include <stdio.h>
#include "../test/myheader.h"

// Object-like macro
#define NUMBER 100

// Function-like macro
#define SQUARE(x) ((x) * (x))

int main()
{
    int a = NUMBER;
    int b = SQUARE(5);

    printf("Number = %d\n", a);
    printf("Square = %d\n", b);

    return 0;
}
```

## 9. Expected Preprocessing Behaviour

The preprocessor performs the following operations:

1. Removes comments from the source code.
2. Expands the user-defined header file.
3. Replaces supported macro definitions with their corresponding values.
4. Writes the processed source code into an `.i` file.

System header directives such as `#include <stdio.h>` are preserved rather than expanded.

## 10. Limitations

This project is an educational implementation of basic C preprocessing concepts. It does not implement the complete C standard preprocessor.

Current limitations include:

- System header files are preserved, not expanded.
- Nested header inclusion is not fully supported.
- Header file paths are resolved relative to the program's current working directory.
- Advanced macro features such as recursive expansion, stringification (`#`), and token pasting (`##`) are not implemented.
- Some advanced preprocessing syntax and edge cases are not supported.

## 11. Future Enhancements

- Implement nested header file inclusion.
- Improve header file path resolution.
- Support recursive macro expansion.
- Implement additional macro operators.
- Improve error handling and input validation.
- Increase compatibility with standard C preprocessing behaviour.

## 12. Author

**Project:** PREPROCESSOR – C Source Code Preprocessing Tool

**Language:** C

**Repository:** https://github.com/T2306-2004/PREPROCESSOR

---

*This project is developed for learning and understanding the fundamental concepts of C preprocessing.*