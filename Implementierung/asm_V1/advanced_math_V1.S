.intel_syntax noprefix

.global asm_impl_custom_sqrt_above_one_V1
.global asm_impl_custom_sqrt_below_one_V1
.global asm_impl_custom_power_of_one_half_V1
.global asm_impl_custom_multiple_power_of_two_V1

.equ MAX_SQRT_ITERATION, 20

// void asm_impl_custom_sqrt_above_one(fixed_point_float_representation *fixed_point_float_target, fixed_point_float_representation *result);
asm_impl_custom_sqrt_above_one_V1:
    push r12
    push r13
    sub rsp, 216

    // [rsp + 208]  => result
    // [rsp + 200]  => fixed_point_float_target
    // [rsp + 160]  => top_ceiling
    // [rsp + 120]  => low_ceiling
    // [rsp + 80]   => current_result
    // [rsp + 40]   => middle
    // [rsp]        => squared_middle

    mov [rsp + 200], rdi
    mov [rsp + 208], rsi

    xor rcx, rcx

    mov [rsp + 120], rcx
    mov [rsp + 128], rcx
    mov rax, 4294967296 // 1
    mov QWORD PTR [rsp + 136], rax
    mov [rsp + 144], rcx
    mov [rsp + 152], rcx

    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov rax, 8589934592 // 2.0
    mov QWORD PTR [rsp + 176], rax
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    // current result
    mov [rsp + 80], rcx
    mov [rsp + 88], rcx
    mov [rsp + 96], rcx
    mov [rsp + 104], rcx
    mov [rsp + 112], rcx

    lea rdi, [rsp + 160] // top_ceiling
    mov rsi, rdi
    lea rdx, [rsp + 80] // current_result
    call asm_fixed_point_float_mul

.Lasm_impl_custom_sqrt_above_one_first_while_start_V1:
    lea rdi, [rsp + 80] // current result
    mov rsi, [rsp + 200] // fixed_point_float_target
    call asm_fixed_point_float_smaller_V1
    cmp rax, 0
    je .Lasm_impl_custom_sqrt_above_one_first_while_end_V1

    lea rdi, [rsp + 120] // low ceiling
    call asm_left_shift_fixed_point_float_V1

    lea rdi, [rsp + 120] // low ceiling
    mov rsi, 1
    lea rdx, [rsp + 160] // top ceiling
    call asm_left_shift_fixed_point_float_copy_V1

    xor rcx, rcx
    mov [rsp + 80], rcx
    mov [rsp + 88], rcx
    mov [rsp + 96], rcx
    mov [rsp + 104], rcx
    mov [rsp + 112], rcx

    lea rdi, [rsp + 160] // top_ceiling
    mov rsi, rdi // top_ceiling
    lea rdx, [rsp + 80] // current_result
    call asm_fixed_point_float_mul_V1

    jmp .Lasm_impl_custom_sqrt_above_one_first_while_start_V1

.Lasm_impl_custom_sqrt_above_one_first_while_end_V1:

    mov r12, 0 // counter
.Lasm_impl_custom_sqrt_above_one_for_loop_start_V1:
    cmp r12, MAX_SQRT_ITERATION
    je .Lasm_impl_custom_sqrt_above_one_for_loop_end_V1

    //cmp r12, 3
    //je asm_impl_custom_sqrt_above_one_for_loop_end

    lea rdi, [rsp + 160] // top_ceiling
    lea rsi, [rsp + 40] // middle
    call asm_copy_fixed_point_float_V1

    lea rdi, [rsp + 40] // middle
    lea rsi, [rsp + 120] // low_ceiling
    call asm_fixed_point_float_sub_V1

    lea rdi, [rsp + 40] // middle
    call asm_right_shift_fixed_point_float_V1

    lea rdi, [rsp + 40] // middle
    lea rsi, [rsp + 120] // low_ceiling
    call asm_fixed_point_float_plus_V1

    lea rdi, [rsp + 40]
    lea rsi, [rsp + 160]
    call asm_fixed_point_float_bigger_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_above_one_for_loop_end_2_V1

    xor rcx, rcx
    mov [rsp + 0], rcx
    mov [rsp + 8], rcx
    mov [rsp + 16], rcx
    mov [rsp + 24], rcx
    mov [rsp + 32], rcx

    lea rdi, [rsp + 40] // middle
    mov rsi, rdi // middle
    lea rdx, [rsp] // squared_middle
    call asm_fixed_point_float_mul_V1

    lea rdi, [rsp] // squared_middle
    mov rsi, [rsp + 200] // target
    call asm_fixed_point_float_same_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_above_one_for_loop_end_V1 // => middle has the result

    lea rdi, [rsp] // squared_middle
    mov rsi, [rsp + 200] // target
    call asm_fixed_point_float_smaller_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_above_one_for_loop_point_1_V1

    lea rsi, [rsp + 160] // top_ceiling
    jmp .Lasm_impl_custom_sqrt_above_one_for_loop_point_2_V1

.Lasm_impl_custom_sqrt_above_one_for_loop_point_1_V1:
    lea rsi, [rsp + 120] // low_ceiling

.Lasm_impl_custom_sqrt_above_one_for_loop_point_2_V1:
    lea rdi, [rsp + 40] // middle
    call asm_copy_fixed_point_float
.Lasm_impl_custom_sqrt_above_one_for_loop_continue_V1:
    inc r12
    jmp .Lasm_impl_custom_sqrt_above_one_for_loop_start_V1

.Lasm_impl_custom_sqrt_above_one_for_loop_end_V1:

    lea rdi, [rsp + 40] // middle
    mov rsi, [rsp + 208] // result
    call asm_copy_fixed_point_float_V1

    add rsp, 216
    pop r13
    pop r12
    ret

.Lasm_impl_custom_sqrt_above_one_for_loop_end_2_V1:
    lea rdi, [rsp + 120] // middle
    mov rsi, [rsp + 208] // result
    call asm_copy_fixed_point_float_V1

    add rsp, 216
    pop r13
    pop r12
    ret


asm_impl_custom_sqrt_below_one_V1:
    push r12
    push r13
    sub rsp, 216

    // [rsp + 208]  => result
    // [rsp + 200]  => fixed_point_float_target
    // [rsp + 160]  => top_ceiling
    // [rsp + 120]  => low_ceiling
    // [rsp + 80]   => current_result
    // [rsp + 40]   => middle
    // [rsp]        => squared_middle

    mov [rsp + 200], rdi
    mov [rsp + 208], rsi

    xor rcx, rcx

    mov [rsp + 120], rcx
    mov [rsp + 128], rcx
    mov rax, 2147483648 // 0.5
    mov QWORD PTR [rsp + 136], rax
    mov [rsp + 144], rcx
    mov [rsp + 152], rcx

    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov rax, 4294967296 // 1
    mov QWORD PTR [rsp + 176], rax
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    // current result
    mov [rsp + 80], rcx
    mov [rsp + 88], rcx
    mov [rsp + 96], rcx
    mov [rsp + 104], rcx
    mov [rsp + 112], rcx

    lea rdi, [rsp + 120] // low_ceiling
    mov rsi, rdi
    lea rdx, [rsp + 80] // current_result
    call asm_fixed_point_float_mul_V1

.Lasm_impl_custom_sqrt_below_one_first_while_start_V1:
    lea rdi, [rsp + 80] // current result
    mov rsi, [rsp + 200] // fixed_point_float_target
    call asm_fixed_point_float_bigger_V1
    cmp rax, 0
    je .Lasm_impl_custom_sqrt_below_one_first_while_end_V1

    lea rdi, [rsp + 160] // top ceiling
    call asm_right_shift_fixed_point_float_V1

    lea rdi, [rsp + 160] // top ceiling
    mov rsi, 1
    lea rdx, [rsp + 120] // low ceiling
    call asm_right_shift_fixed_point_float_copy_V1

    xor rcx, rcx
    mov [rsp + 80], rcx
    mov [rsp + 88], rcx
    mov [rsp + 96], rcx
    mov [rsp + 104], rcx
    mov [rsp + 112], rcx

    lea rdi, [rsp + 120] // low_ceiling
    mov rsi, rdi // low_ceiling
    lea rdx, [rsp + 80] // current_result
    call asm_fixed_point_float_mul_V1

    jmp .Lasm_impl_custom_sqrt_below_one_first_while_start_V1

.Lasm_impl_custom_sqrt_below_one_first_while_end_V1:

    mov r12, 0 // counter
.Lasm_impl_custom_sqrt_below_one_for_loop_start_V1:
    cmp r12, MAX_SQRT_ITERATION
    je .Lasm_impl_custom_sqrt_below_one_for_loop_end_V1

    lea rdi, [rsp + 160] // top_ceiling
    lea rsi, [rsp + 40] // middle
    call asm_copy_fixed_point_float_V1

    lea rdi, [rsp + 40] // middle
    lea rsi, [rsp + 120] // low_ceiling
    call asm_fixed_point_float_sub_V1

    lea rdi, [rsp + 40] // middle
    call asm_right_shift_fixed_point_float_V1

    lea rdi, [rsp + 40] // middle
    lea rsi, [rsp + 120] // low_ceiling
    call asm_fixed_point_float_plus_V1

    lea rdi, [rsp + 40]
    lea rsi, [rsp + 160]
    call asm_fixed_point_float_bigger_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_below_one_for_loop_end_2_V1

    xor rcx, rcx
    mov [rsp + 0], rcx
    mov [rsp + 8], rcx
    mov [rsp + 16], rcx
    mov [rsp + 24], rcx
    mov [rsp + 32], rcx

    lea rdi, [rsp + 40] // middle
    mov rsi, rdi // middle
    lea rdx, [rsp] // squared_middle
    call asm_fixed_point_float_mul_V1

    lea rdi, [rsp] // squared_middle
    mov rsi, [rsp + 200] // target
    call asm_fixed_point_float_same_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_below_one_for_loop_end_V1 // => middle has the result

    lea rdi, [rsp] // squared_middle
    mov rsi, [rsp + 200] // target
    call asm_fixed_point_float_smaller_V1
    cmp rax, 1
    je .Lasm_impl_custom_sqrt_below_one_for_loop_point_1_V1

    lea rsi, [rsp + 160] // top_ceiling
    jmp .Lasm_impl_custom_sqrt_below_one_for_loop_point_2_V1

.Lasm_impl_custom_sqrt_below_one_for_loop_point_1_V1:
    lea rsi, [rsp + 120] // low_ceiling

.Lasm_impl_custom_sqrt_below_one_for_loop_point_2_V1:
    lea rdi, [rsp + 40] // middle
    call asm_copy_fixed_point_float_V1
.Lasm_impl_custom_sqrt_below_one_for_loop_continue_V1:
    inc r12
    jmp .Lasm_impl_custom_sqrt_below_one_for_loop_start_V1

.Lasm_impl_custom_sqrt_below_one_for_loop_end_V1:

    lea rdi, [rsp + 40] // middle
    mov rsi, [rsp + 208] // result
    call asm_copy_fixed_point_float_V1

    add rsp, 216
    pop r13
    pop r12
    ret

.Lasm_impl_custom_sqrt_below_one_for_loop_end_2_V1:
    lea rdi, [rsp + 120] // middle
    mov rsi, [rsp + 208] // result
    call asm_copy_fixed_point_float_V1

    add rsp, 216
    pop r13
    pop r12
    ret



// void asm_impl_custom_power_of_one_half(fixed_point_float_representation *base, fixed_point_float_representation *result);
asm_impl_custom_power_of_one_half_V1:
    sub rsp, 40
    push rdi
    push rsi
    
    xor rcx, rcx

    mov [rsp + 16], rcx
    mov [rsp + 24], rcx
    mov rax, 4294967296 // 1
    mov QWORD PTR [rsp + 32], rax
    mov [rsp + 40], rcx
    mov [rsp + 48], rcx

    lea rsi, [rsp + 16]
    call asm_fixed_point_float_smaller_V1

    mov rdi, [rsp + 8]
    mov rsi, [rsp]

    cmp rax, 1
    je .Lasm_impl_custom_power_of_one_half_smaller_V1

    call asm_impl_custom_sqrt_above_one_V1
    jmp .Lasm_impl_custom_power_of_one_half_end_V1

.Lasm_impl_custom_power_of_one_half_smaller_V1:
    call asm_impl_custom_sqrt_below_one_V1

.Lasm_impl_custom_power_of_one_half_end_V1:
    pop rsi
    pop rdi
    add rsp, 40
    ret


// void asm_impl_custom_multiple_power_of_two(fixed_point_float_representation *base, int times, fixed_point_float_representation *result);
asm_impl_custom_multiple_power_of_two_V1:
    push r12
    push r13
    sub rsp, 104
    // [rsp + 64]   => current
    // [rsp + 24]   => temp
    // [rsp + 16]   => base
    // [rsp + 8]    => times
    // [rsp]        => result

    mov [rsp + 16], rdi
    mov [rsp + 8], rsi
    mov [rsp], rdx
    mov r13, rsi

    cmp rsi, 0
    je .Lasm_impl_custom_multiple_power_of_two_1_V1

    mov rdi, [rsp + 16]
    lea rsi, [rsp + 64]
    call asm_copy_fixed_point_float_V1
    
    mov r12, 1 // counter

.Lasm_impl_custom_multiple_power_of_two_first_loop_start_V1:
    cmp r12, r13
    jge .Lasm_impl_custom_multiple_power_of_two_first_loop_end_V1

    // clear temp
    xor rcx, rcx
    mov [rsp + 24], rcx
    mov [rsp + 32], rcx
    mov [rsp + 40], rcx
    mov [rsp + 48], rcx
    mov [rsp + 56], rcx

    lea rdi, [rsp + 64] // current
    mov rsi, rdi
    lea rdx, [rsp + 24] // temp
    call asm_fixed_point_float_mul_V1

    // copy temp => current
    lea rdi, [rsp + 24]
    lea rsi, [rsp + 64]
    call asm_copy_fixed_point_float_V1

    inc r12
    jmp .Lasm_impl_custom_multiple_power_of_two_first_loop_start_V1
.Lasm_impl_custom_multiple_power_of_two_first_loop_end_V1:

    mov r12, 0 // counter
.Lasm_impl_custom_multiple_power_of_two_second_loop_start_V1:
    cmp r12, r13
    jle .Lasm_impl_custom_multiple_power_of_two_second_loop_end_V1

    // clear temp
    xor rcx, rcx
    mov [rsp + 24], rcx
    mov [rsp + 32], rcx
    mov [rsp + 40], rcx
    mov [rsp + 48], rcx
    mov [rsp + 56], rcx

    lea rdi, [rsp + 64] // current
    lea rsi, [rsp + 24] // temp
    call asm_impl_custom_power_of_one_half_V1

    // copy temp => current
    lea rdi, [rsp + 24]
    lea rsi, [rsp + 64]
    call asm_copy_fixed_point_float_V1

    dec r12
    jmp .Lasm_impl_custom_multiple_power_of_two_second_loop_start_V1
.Lasm_impl_custom_multiple_power_of_two_second_loop_end_V1:
    lea rdi, [rsp + 64]
    mov rsi, [rsp]
    call asm_copy_fixed_point_float_V1

    add rsp, 104
    pop r13
    pop r12
    ret

.Lasm_impl_custom_multiple_power_of_two_1_V1:
// return 1
    xor rcx, rcx
    mov [rdx], rcx
    mov [rdx + 8], rcx
    mov rax, 4294967296 // 1
    mov QWORD PTR [rdx + 16], rax
    mov [rdx + 24], rcx
    mov [rdx + 32], rcx
    add rsp, 104
    pop r13
    pop r12
    ret
 