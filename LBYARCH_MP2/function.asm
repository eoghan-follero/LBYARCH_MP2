section .data
    denominator dd 255.0

section .text
bits 64
default rel

global imgCvtGrayInttoFloat 

imgCvtGrayInttoFloat: 
    movss xmm0, [denominator]   ; store 255.0 into xmm1
    xor eax, eax                ; sets eax to 0
    imul ecx, edx               ; height * width
    
    cmp ecx, 0                  ; checks if input <= 0
    jle .finish                 ; terminate if input <= 0

.conversion:
    mov al, [r8]                ; store pixel value
    cvtsi2ss xmm1, eax          ; convert integer to float
    divss xmm1, xmm0            ; pixel value / 255.0
    movss [r9], xmm1            ; store float into then output
    add r8, 1                   ; move input pointer
    add r9, 4                   ; move output pointer
    dec ecx                     ; decrement remaining pixel count 
    jnz .conversion             ; loop if ecx != 0

.finish:
    ret