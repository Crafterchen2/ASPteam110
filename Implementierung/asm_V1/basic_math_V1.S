.intel_syntax noprefix

.global asm_fixed_point_float_plus_V1
.global asm_fixed_point_float_sub_V1
.global asm_fixed_point_float_mul_V1

// void asm_fixed_point_float_plus(fixed_point_float_representation *first, fixed_point_float_representation *second);
asm_fixed_point_float_plus_V1:

    mov rcx, [rsi + 32]
    add [rdi + 32], rcx

    mov rcx, [rsi + 24]
    adc [rdi + 24], rcx

    mov rcx, [rsi + 16]
    adc [rdi + 16], rcx

    mov rcx, [rsi + 8]
    adc [rdi + 8], rcx

    mov rcx, [rsi]
    adc [rdi], rcx

    ret

// void asm_fixed_point_float_sub(fixed_point_float_representation *first, fixed_point_float_representation *second);

asm_fixed_point_float_sub_V1:

    sub rcx, [rsi + 32]
    add [rdi + 32], rcx

    mov rcx, [rsi + 24]
    sbb [rdi + 24], rcx

    mov rcx, [rsi + 16]
    sbb [rdi + 16], rcx

    mov rcx, [rsi + 8]
    sbb [rdi + 8], rcx

    mov rcx, [rsi]
    sbb [rdi], rcx

    ret
 
// void asm_fixed_point_float_mul(fixed_point_float_representation *first, fixed_point_float_representation *second, fixed_point_float_representation *result);
// new, fast variant
asm_fixed_point_float_mul_V1:
    push r12
    push r13
    push r14
    push r15
    push rbx
    sub rsp, 64
    mov r14, rsp
    mov rbx, rsi

    mov [rsp + 40], rdi
    mov [rsp + 48], rsi
    mov [rsp + 56], rdx

    mov r13, 0 // Counter
    mov r12, [rbx + 16]
    shr r12, 32

    // Check if all bits are zero
    cmp r12, 0
    // If yes, skip loop
    je .Lfirst_loop_end_V1
.Lfirst_loop_start_V1:    
    cmp r13, 32
    je .Lfirst_loop_end_V1

    test r12, 1
    jz .Lfirst_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    mov rdx, r14
    call asm_left_shift_fixed_point_float_copy
    
    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
.Lfirst_loop_continue_V1:
    inc r13
    shr r12
    jmp .Lfirst_loop_start_V1

.Lfirst_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 8]
    cmp r12, 0
    je .Lsecond_loop_end_V1
.Lsecond_loop_start_V1:    
    cmp r13, 64
    je .Lsecond_loop_end_V1

    test r12, 1
    jz .Lsecond_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 32
    mov rdx, r14
    call asm_left_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
.Lsecond_loop_continue_V1:
    inc r13
    shr r12
    jmp .Lsecond_loop_start_V1

.Lsecond_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx]
    cmp r12, 0
    je .Lthird_loop_end_V1
.Lthird_loop_start_V1:    
    cmp r13, 64
    je .Lthird_loop_end_V1

    test r12, 1
    jz .Lthird_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 96
    mov rdx, r14
    call asm_left_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
.Lthird_loop_continue_V1:
    inc r13
    shr r12
    jmp .Lthird_loop_start_V1

.Lthird_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 16]
    mov r15, 0b10000000000000000000000000000000 // mask
    cmp r12, 0
    je .Lfourth_loop_end_V1
.Lfourth_loop_start_V1:    
    cmp r13, 64
    je .Lfourth_loop_end_V1

    test r12, r15
    jz .Lfourth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 1
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy_V1

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus_V1
    
.Lfourth_loop_continue_V1:
    inc r13
    shr r15
    jmp .Lfourth_loop_start_V1

.Lfourth_loop_end_V1:


    mov r13, 0 // Counter
    mov r12, [rbx + 24]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
    cmp r12, 0
    je .Lfifth_loop_end_V1
.Lfifth_loop_start_V1:    
    cmp r13, 64
    je .Lfifth_loop_end_V1

    test r12, r15
    jz .Lfifth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 33
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy_V1

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus_V1
    
.Lfifth_loop_continue_V1:
    inc r13
    shr r15
    jmp .Lfifth_loop_start_V1

.Lfifth_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 32]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
    cmp r12, 0
    je .Lsixth_loop_end_V1
.Lsixth_loop_start_V1:    
    cmp r13, 64
    je .Lsixth_loop_end_V1

    test r12, r15
    jz .Lsixth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 97
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy_V1

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus_V1
    
.Lsixth_loop_continue_V1:
    inc r13
    shr r15
    jmp .Lsixth_loop_start_V1

.Lsixth_loop_end_V1:

    add rsp, 64
    pop rbx
    pop r15
    pop r14
    pop r13
    pop r12
    ret    