section .data
  var1 dq 255.0

section .text
bits 64
default rel

global imgCvtGrayIntToDouble_ASM

imgCvtGrayIntToDouble_ASM:
  ; Windows x64 calling convention:
  ; RCX = input array
  ; RDX = output array
  ; R8  = height
  ; R9  = width

  MOV RAX, R8
  IMUL RAX, R9                  ; get total number of pixels

  MOV R10, 0                    ; loop counter
  MOVSD XMM1, [var1]            ; load 255.0

convertLoop:
  CMP R10, RAX
  JGE done

  XOR R11D, R11D                ; clear R11D
  MOV R11B, [RCX + R10]         ; load 1-byte pixel value

  CVTSI2SD XMM2, R11D           ; convert pixel to double val
  DIVSD XMM2, XMM1              ; divide pixel value by 255.0

  MOVSD [RDX + R10 * 8], XMM2   ; store result ( * 8 because its 8 bytes per double)

  INC R10                       ; move to next pixel
  JMP convertLoop

done:
  RET
