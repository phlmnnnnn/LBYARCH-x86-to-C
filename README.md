# LBYARCH x86 to C Project (Grayscale Image Conversion: uint8 to double)

**Group members:** Philomena Marie F. Punzalan, Andie Kirsten Woo
 
## Specifications
- **Function:** `imgCvtGrayIntToDouble(height, width, src, dst)` (x86-64 assembly, NASM)
- **Task:** Convert a grayscale image from 8-bit unsigned integer pixels (0-255) to double-precision floats (0-1) using `f = i / 255`

<br>

- **Input:** height, width, integer pixel values
- **Output:** double float pixel values

<br>

- **Assembly:** uses scalar SIMD registers (`xmm0`, `xmm1`) and scalar SIMD floating-point instructions (`cvtsi2sd`, `divsd`, `movsd`)
- **C:** collects the input, allocates memory for the images, prints the output, and times the asm call

## Files
- `ccode.c`: C driver (input, memory allocation, output, timing, correctness check)
- `asmcode.asm`: x86-64 assembly implementation

## Execution time (average of 30 runs)
| Image size | Average time (ms) |
|---|---|
| 10 x 10 | ______ |
| 100 x 100 | ______ |
| 1000 x 1000 | ______ |

Machine: ________

## Performance analysis

## Correctness check


## Videos
- C and x86-64 program (source code, compilation, execution): _link_
