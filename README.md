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

| Image size | Pixels | Average time (30 runs) |
|---|---|---|
| 10 x 10 | 100 | 0.000342 ms |
| 100 x 100 | 10,000 | 0.071484 ms |
| 1000 x 1000 | 1,000,000 | 7.045337 |

- **Build:** x64 Debug (through Visual Studio)
- **Machine:** AMD Ryzen 9 8945HS (4.00 GHz), 32 GB RAM, Windows 11 (64-bit)

The results show that execution time increases as the image size and number of pixels increase. The 10 × 10 image took an average of 0.000342 ms, while the 100 × 100 image took 0.071484 ms. The largest image, 1000 × 1000, took 7.045337 ms.

This is expected because the assembly function processes each pixel individually. Larger images require more loop iterations and conversion operations, resulting in longer execution times.

Overall, the results show that our assembly implementation can handle different image sizes, with execution time increasing as the number of pixels grows.


## Correctness check
The output of the assembly function `imgCvtGrayIntToDouble()` is compared against a reference implementation written in plain C, `imgCvtGrayIntToDouble_C()`, which computes `input[i] / 255.0` for every pixel. The C version is only used to verify the result and for the stated correctness check from the specification. The conversion itself is done in assembly.
 
The comparison is done by `checkMatch()`, which goes through every pixel and counts it as correct if the absolute difference between the two outputs is below `1e-12`. This is well above the rounding error of a `double` for values between 0 and 1 (around `1e-16`). The program prints `Correct: YES` only if every pixel matches.
 
- **Sample image (3 x 4 from the spec):** The assembly and C outputs are both printed to 2 decimals, they are identical, and both match the expected output in the specification.
- **Random images (10 x 10, 100 x 100, 1000 x 1000):** The check runs once per size after the 30 timed runs, so it does not affect the timing. All three print `Correct: YES`.
- **10 x 10 example:** the random input and both outputs are printed so the results can be compared by eye.

## Screenshot of a run through Visual Studio
<img width="1170" height="1698" alt="image" src="https://github.com/user-attachments/assets/1aaa6652-dbc5-4930-8cc5-47e63f4d525e" />


## Video
- C and x86-64 program (source code, compilation, execution): _[link](https://drive.google.com/file/d/1aBJMiRN-kysXlChveviKPFAUycNX8bk6/view?usp=sharing)_

## How to Build and Run
**Requirements:** Windows 10/11 x64, Visual Studio with the C/C++ workload, and NASM (the project calls `nasm.exe` with `-f win64`).

1. Clone the repo and open `LBYARCH x86-to-C.slnx` in Visual Studio.
2. Set the configuration to **Debug** and the platform to **x64**.
3. Build with **Build > Build Solution**. `asmcode.asm` is assembled by NASM through a custom build step, then linked with `ccode.c`.
4. Run with **Debug > Start Without Debugging** (Ctrl+F5).

The program prints the 3 x 4 sample output from the ASM and C versions, the correctness result, then the average time over 30 runs for 10 x 10, 100 x 100 and 1000 x 1000 images.
