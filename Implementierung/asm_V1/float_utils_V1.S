.intel_syntax noprefix

.global asm_deconstruct_float_V1
.global asm_construct_float_V1

// void asm_deconstruct_float(float f, unsigned int* sign, unsigned int* exponent, unsigned int* fraction);
asm_deconstruct_float_V1:

    // xmm0 => f
    // rdi => *sign
    // rsi => *exponent
    // rdx => *fraction

    movq rax, xmm0
    and eax, 0b10000000000000000000000000000000
    shr rax, 31
    mov [rdi], rax

    movq rax, xmm0
    and eax, 0b01111111100000000000000000000000
    shr rax, 23
    mov [rsi], rax

    movq rax, xmm0
    and eax, 0b00000000011111111111111111111111
    mov [rdx], rax

    ret

// float asm_construct_float(unsigned int sign, unsigned int exponent, unsigned int fraction);
asm_construct_float_V1:
    // rdi => sign
    // rsi => exponent
    // rdx => fraction
    
    shl edi, 31
    shl esi, 23

    xor eax, eax

    or eax, edi
    or eax, esi
    or eax, edx

    movq xmm0, rax

    ret