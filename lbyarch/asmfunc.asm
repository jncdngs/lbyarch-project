section .text
global dot_asm

dot_asm:
    mov rax, 0         ; idx
    cvtsi2sd xmm0, rax ; sum accumulatr

    cmp r9, 0 ; r9 = n
    je .done

.loop:
    movsd xmm1, [rdx + rax*8] ; A[i]
    mulsd xmm1, [r8 + rax*8]  ; xmm1 = A[i] * B[i]
    addsd xmm0, xmm1          ; xmm0 += A[i] * B[i]

    inc rax
    cmp rax, r9
    jl .loop

.done:
    movsd [rcx], xmm0 ; store result in *sdot (rcx)
    ret
    
    xor rax, rax
    ret
