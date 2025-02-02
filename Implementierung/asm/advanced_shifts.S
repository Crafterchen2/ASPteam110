.intel_syntax noprefix

.global asm_right_shift_fixed_point_float_copy
.global asm_left_shift_fixed_point_float_copy

// void asm_right_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation* fixed_point_float_result);
asm_right_shift_fixed_point_float_copy:
    push rdi
    push rsi
    push rdx

    mov rsi, rdx
    call asm_copy_fixed_point_float

    pop rdx
    pop rsi
    pop rdi

.Lasm_right_shift_fixed_point_float_copy_loop:
    sub rsi, 0
    jz .Lasm_right_shift_fixed_point_float_copy_end

    push rdi
    push rsi
    push rdx
    mov rdi, rdx
    call asm_right_shift_fixed_point_float

    pop rdx
    pop rsi
    pop rdi

    dec rsi
    jmp .Lasm_right_shift_fixed_point_float_copy_loop

.Lasm_right_shift_fixed_point_float_copy_end:
    ret

// void asm_left_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation* fixed_point_float_result);
asm_left_shift_fixed_point_float_copy:
    push rdi
    push rsi
    push rdx

    mov rsi, rdx
    call asm_copy_fixed_point_float

    pop rdx
    pop rsi
    pop rdi

.Lasm_left_shift_fixed_point_float_copy_loop:
    sub rsi, 0
    jz .Lasm_left_shift_fixed_point_float_copy_end

    push rdi
    push rsi
    push rdx
    mov rdi, rdx
    call asm_left_shift_fixed_point_float

    pop rdx
    pop rsi
    pop rdi

    dec rsi
    jmp .Lasm_left_shift_fixed_point_float_copy_loop

.Lasm_left_shift_fixed_point_float_copy_end:
    ret    