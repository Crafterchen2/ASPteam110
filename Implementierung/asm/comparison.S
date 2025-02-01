.intel_syntax noprefix

.global asm_fixed_point_float_same
.global asm_fixed_point_float_smaller
.global asm_fixed_point_float_bigger

// unsigned char asm_fixed_point_float_same(fixed_point_float_representation *first, fixed_point_float_representation *second);
asm_fixed_point_float_same:
    mov rax, 1
    mov rdx, 0

    mov rcx, QWORD PTR [rdi]
    cmp rcx, QWORD PTR [rsi]
    cmovne rax, rdx

    mov rcx, QWORD PTR [rdi + 8]
    cmp rcx, QWORD PTR [rsi + 8]
    cmovne rax, rdx

    mov rcx, QWORD PTR [rdi + 16]
    cmp rcx, QWORD PTR [rsi + 16]
    cmovne rax, rdx

    mov rcx, QWORD PTR [rdi + 24]
    cmp rcx, QWORD PTR [rsi + 24]
    cmovne rax, rdx

    mov rcx, QWORD PTR [rdi + 32]
    cmp rcx, QWORD PTR [rsi + 32]
    cmovne rax, rdx

    ret

// unsigned char asm_fixed_point_float_bigger(fixed_point_float_representation *first, fixed_point_float_representation *second);
asm_fixed_point_float_bigger:

    mov rcx, [rdi]
    cmp rcx, [rsi]
    jb .Lasm_fixed_point_float_bigger_false
    ja .Lasm_fixed_point_float_bigger_true

    mov rcx, [rdi + 8]
    cmp rcx, [rsi + 8]
    jb .Lasm_fixed_point_float_bigger_false
    ja .Lasm_fixed_point_float_bigger_true

    mov rcx, [rdi + 16]
    cmp rcx, [rsi + 16]
    jb .Lasm_fixed_point_float_bigger_false
    ja .Lasm_fixed_point_float_bigger_true

    mov rcx, [rdi + 24]
    cmp rcx, [rsi + 24]
    jb .Lasm_fixed_point_float_bigger_false
    ja .Lasm_fixed_point_float_bigger_true

    mov rcx, [rdi + 32]
    cmp rcx, [rsi + 32]
    jb .Lasm_fixed_point_float_bigger_false
    ja .Lasm_fixed_point_float_bigger_true

.Lasm_fixed_point_float_bigger_false:
    mov rax, 0
    ret

.Lasm_fixed_point_float_bigger_true:
    mov rax, 1
    ret

// unsigned char asm_fixed_point_float_smaller(fixed_point_float_representation *first, fixed_point_float_representation *second);
asm_fixed_point_float_smaller:

    mov rcx, [rdi]
    cmp rcx, [rsi]
    ja .Lasm_fixed_point_float_smaller_false
    jb .Lasm_fixed_point_float_smaller_true

    mov rcx, [rdi + 8]
    cmp rcx, [rsi + 8]
    ja .Lasm_fixed_point_float_smaller_false
    jb .Lasm_fixed_point_float_smaller_true

    mov rcx, [rdi + 16]
    cmp rcx, [rsi + 16]
    ja .Lasm_fixed_point_float_smaller_false
    jb .Lasm_fixed_point_float_smaller_true

    mov rcx, [rdi + 24]
    cmp rcx, [rsi + 24]
    ja .Lasm_fixed_point_float_smaller_false
    jb .Lasm_fixed_point_float_smaller_true

    mov rcx, [rdi + 32]
    cmp rcx, [rsi + 32]
    ja .Lasm_fixed_point_float_smaller_false
    jb .Lasm_fixed_point_float_smaller_true

.Lasm_fixed_point_float_smaller_false:
    mov rax, 0
    ret

.Lasm_fixed_point_float_smaller_true:
    mov rax, 1
    ret    