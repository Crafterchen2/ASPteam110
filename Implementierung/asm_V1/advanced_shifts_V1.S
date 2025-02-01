.intel_syntax noprefix

.global asm_right_shift_fixed_point_float_copy_V1
.global asm_left_shift_fixed_point_float_copy_V1

// void asm_right_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation* fixed_point_float_result);
asm_right_shift_fixed_point_float_copy_V1:
    push rdi
    push rsi
    push rdx

    mov rsi, rdx
    call asm_copy_fixed_point_float_V1

    pop rdx
    pop rsi
    pop rdi

.Lasm_right_shift_fixed_point_float_copy_loop_V1:
    sub rsi, 0
    jz .Lasm_right_shift_fixed_point_float_copy_end_V1

    push rdi
    push rsi
    push rdx
    mov rdi, rdx
    call asm_right_shift_fixed_point_float_V1
    pop rdx
    pop rsi
    pop rdi

    dec rsi
    jmp .Lasm_right_shift_fixed_point_float_copy_loop_V1

.Lasm_right_shift_fixed_point_float_copy_end_V1:
    ret

// void asm_left_shift_fixed_point_float_copy(fixed_point_float_representation* fixed_point_float, int times, fixed_point_float_representation* fixed_point_float_result);
asm_left_shift_fixed_point_float_copy_V1:
    push rdi
    push rsi
    push rdx

    mov rsi, rdx
    call asm_copy_fixed_point_float_V1

    pop rdx
    pop rsi
    pop rdi

.Lasm_left_shift_fixed_point_float_copy_loop_V1:
    sub rsi, 0
    jz .Lasm_left_shift_fixed_point_float_copy_end_V1

    push rdi
    push rsi
    push rdx
    mov rdi, rdx
    call asm_left_shift_fixed_point_float_V1

    pop rdx
    pop rsi
    pop rdi

    dec rsi
    jmp .Lasm_left_shift_fixed_point_float_copy_loop_V1

.Lasm_left_shift_fixed_point_float_copy_end_V1:
    ret    