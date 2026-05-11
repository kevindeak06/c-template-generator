# c-template-generator (alap)

A minimal command-line utility written in C that generates entry-point boilerplate code for C, Java, Python, and Bash. 

## Features
* Generates standard template files (`main.c`, `Main.java`, `main.py`, `main.sh`).
* **Overwrite protection**: Safely aborts if the target file already exists.
* **Stdout piping**: Use the `--stdout` flag to print the code to the terminal instead of writing to a file.
* Zero external dependencies.

## Compilation
Compile using `gcc`:
```bash
gcc alap.c -o alap
