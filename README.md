# LBYARCH S30B x86-to-C Interface Programming Project

## Project Members
* Eoghan Allen V. Follero

## Project files
* **C (`main.c`):** Handles user input and output, heap memory allocation, output validation, and performance benchmarking.
* **x86-64 Assembly (`function.asm`):** Implements `imgCvtGrayInttoFloat` using scalar SIMD registers and scalar single-precision floating-point instructions.

## How to Compile and Run
Requires **NASM** and **GCC (MinGW-w64)** on Windows. Run the following commands in the project directory:

```bash
# Assemble the x86-64 source file
nasm -f win64 function.asm -o function.obj

# Compile the C program
gcc -c main.c -o main.obj

# Link both object files into an executable file
gcc main.obj function.obj -o main.exe

# Run the program
main.exe
```

### Sample Input
```text
3 4
64, 89, 114, 84
140, 166, 191, 84
216, 242, 38, 84
```

### Expected Output
```text
0.25 0.35 0.45 0.33
0.55 0.65 0.75 0.33
0.85 0.95 0.15 0.33
```

## Execution Time and Performance Analysis
Each image size was initialized with random 8-bit pixel values and was timed across 30 runs using Window's `QueryPerformanceCounter()` function.

| Image Size | x86-64 ASM Average Time | C Average Time | Output |
| :---: | :---: | :---: | :---: |
| 10 × 10 | 0.000477 ms | 0.000367 ms | Pass |
| 100 × 100 | 0.045960 ms | 0.035833 ms | Pass |
| 1000 × 1000 | 4.547230 ms | 4.821503 ms | Pass |

In 30 runs, the execution time increases steadily with the image size, with C running slightly faster on the `10 × 10` (`0.000367 ms` vs. `0.000477 ms`) and 
`100 × 100` (`0.035833 ms` vs. `0.045960 ms`) tests. This is due to the assembly loop which runs first and takes the initial cache loading cost. On the `1000 × 1000` image,
the x86-64 assembly version performed better than C (`4.547230 ms` vs. `4.821503 ms`) since it directly uses registers and scalar SIMD instructions which handled the workload
more efficiently.

## Program Output
The output is verified by the function `verifyOutput()`, which compares every pixel produced by `imgCvtGrayInttoFloat` against the C reference implementation (`conversionRef`).

![Program Output and Correctness Check](Output.png)

## Demo Video
* [Video Link](https://drive.google.com/file/d/1TsHBonZJ_hT_kvOKo4ot5uoD7lR-Wyds/view?usp=sharing)