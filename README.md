# LBYARCH x86 to C Project (Grayscale Image Conversion: uint8 to double)

**Group members:** Philomena Marie F. Punzalan, Andie Kirsten Woo
 
## Specifications

This project implements a grayscale image conversion program using C and x86-64 assembly language. It converts an image's pixel values from an 8-bit unsigned integer (`uint8`) representation to a double-precision floating-point (`double`) representation.

The assembly function `imgCvtGrayIntToDouble()` performs the conversion by normalizing each pixel value through division by 255.

**Requirements:**
- Implement the `imgCvtGrayIntToDouble()` function using C and x86-64 assembly.
- Use functional scalar SIMD registers.
- Use functional scalar SIMD floating-point instructions.

**Input Format:** Image height, width, and integer pixel values.

Example:
```text
3 4
64,  89,  114, 84
140, 166, 191, 84
216, 242, 38,  84
```
<br>

**Output Format:** Double Float pixel values

Example:

```text
0.25 0.35 0.45 0.33
0.55 0.65 0.75 0.33
0.85 0.95 0.15 0.33
```


<br>

- **Assembly:** uses scalar SIMD registers (`xmm0`, `xmm1`) and scalar SIMD floating-point instructions (`cvtsi2sd`, `divsd`, `movsd`)
- **C:** collects the input, allocates memory for the images, prints the output, and times the asm call

## Files
```
LBYARCH x86-to-C/
├── LBYARCH x86-to-C.slnx
├── LBYARCH x86-to-C/
│   ├── ccode.c                      # C driver: sample image, correctness check, 30-run timing
│   ├── asmcode.asm                  # x86-64 assembly: imgCvtGrayIntToDouble()
│   ├── LBYARCH x86-to-C.vcxproj     
│   └── LBYARCH x86-to-C.vcxproj.filters
├── README.md
├── .gitignore
└── .gitattributes
```

## Performance Analysis
As stated in the specifications, the assembly function was timed over 30 runs for each image size, using random 8-it pixel values. Only the function call to `imgCvtGrayIntToDouble()` was timed. The average is reported per image size, as presented in the table below. 

_add real values_

| Image size | Pixels | Average time (30 runs) |
|---|---|---|
| 10 x 10 | 100 | 0.000342 ms |
| 100 x 100 | 10,000 | 0.071484 ms |
| 1000 x 1000 | 1,000,000 | 7.045337 |

- **Build:** x64 Debug (through Visual Studio)
- **Machine:** CPU, RAM, OS

_add analysis_

## Correctness check
For every image size, the output of `imgCvtGrayIntToDouble()` is compared against a reference computed in plain C (`input[i] / 255.0`). A pixel is counted as correct if the absolute difference is below `1e-12`, which is well above the rounding error of a `double` for values between 0 and 1 (around `1e-16`). The program prints `Correct: YES` only if every pixel matches.

## Screenshot of a run through Visual Studio
<img width="1170" height="1698" alt="image" src="https://github.com/user-attachments/assets/1aaa6652-dbc5-4930-8cc5-47e63f4d525e" />


## Videos
- C and x86-64 program (source code, compilation, execution): _link_
