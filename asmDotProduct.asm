; Yuan Miguel A. Panlilio - LBYARCH S30G

section .data
    sDot    dd 0.0              ; memory variable for the result (4-byte float)

section .text
bits 64
default rel

global asmDotProduct

asmDotProduct:
    xorps   xmm0, xmm0          ; sum = 0.0
    cmp     rcx, 0              ; check if rcx = 0
    je      .done               ; if so, skip loop and proceed to done

.loop:
    movss   xmm1, [rdx]         ; xmm1 = A[i]
    mulss   xmm1, [r8]          ; xmm1 = A[i] * B[i]
    addss   xmm0, xmm1          ; sum += A[i] * B[i]
    add     rdx, 4              ; point to next element of A
    add     r8, 4               ; point to next element of B
    dec     rcx                 ; one less element left
    jnz     .loop               ; repeat until all n elements are done

.done:
    movss   [sDot], xmm0    ; store the result in sDot
    movss   xmm0, [sDot] 
    ret
