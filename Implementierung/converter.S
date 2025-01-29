.intel_syntax noprefix

.global asm_need_left_shift
.global asm_need_right_shift

// unsigned char asm_need_left_shift(fixed_point_float_representation* fixed_point_float);
asm_need_left_shift:
    mov rax, 1
    
    mov rcx, [rdi]
    cmp rcx, 0
    cmovne rax, 0

    mov rcx, [rdi + 8]
    cmp rcx, 0
    cmovne rax,0

    mov rcx, [rdi + 16]
    shr rcx, 32
    cmp rcx, 0
    cmovne rax, 0

    ret

// unsigned char asm_need_right_shift(fixed_point_float_representation* fixed_point_float);

asm_need_right_shift:
    mov rax, 0

    mov rcx, [rdi]
    cmp rcx, 0
    cmovne rax, 1

    mov rcx, [rdi + 8]
    cmp rcx, 0
    cmovne rax, 1

    mov rcx, [rdi + 16]
    shr rcx, 33
    cmp rcx, 0
    cmovne rax, 1

    ret