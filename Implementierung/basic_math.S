.intel_syntax noprefix

.global asm_fixed_point_float_plus
.global asm_fixed_point_float_sub
.global asm_fixed_point_float_mul

// void asm_fixed_point_float_plus(fixed_point_float_representation *first, fixed_point_float_representation *second);
asm_fixed_point_float_plus:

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

asm_fixed_point_float_sub:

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
// old, slow variant
asm_fixed_point_float_mul:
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
first_loop_start:    
    cmp r13, 32
    je first_loop_end

    test r12, 1
    jz first_loop_continue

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
    
first_loop_continue:
    inc r13
    shr r12
    jmp first_loop_start

first_loop_end:

    mov r13, 0 // Counter
    mov r12, [rbx + 8]
second_loop_start:    
    cmp r13, 64
    je second_loop_end

    test r12, 1
    jz second_loop_continue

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
    
second_loop_continue:
    inc r13
    shr r12
    jmp second_loop_start

second_loop_end:

    mov r13, 0 // Counter
    mov r12, [rbx]
third_loop_start:    
    cmp r13, 64
    je third_loop_end

    test r12, 1
    jz third_loop_continue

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
    
third_loop_continue:
    inc r13
    shr r12
    jmp third_loop_start

third_loop_end:

    mov r13, 0 // Counter
    mov r12, [rbx + 16]
    mov r15, 0b10000000000000000000000000000000 // mask
fourth_loop_start:    
    cmp r13, 64
    je fourth_loop_end

    test r12, r15
    jz fourth_loop_continue

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 1
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
fourth_loop_continue:
    inc r13
    shr r15
    jmp fourth_loop_start

fourth_loop_end:


    mov r13, 0 // Counter
    mov r12, [rbx + 24]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
fifth_loop_start:    
    cmp r13, 64
    je fifth_loop_end

    test r12, r15
    jz fifth_loop_continue

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 33
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
fifth_loop_continue:
    inc r13
    shr r15
    jmp fifth_loop_start

fifth_loop_end:

    mov r13, 0 // Counter
    mov r12, [rbx + 32]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
sixth_loop_start:    
    cmp r13, 64
    je sixth_loop_end

    test r12, r15
    jz sixth_loop_continue

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 97
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
sixth_loop_continue:
    inc r13
    shr r15
    jmp sixth_loop_start

sixth_loop_end:

    add rsp, 64
    pop rbx
    pop r15
    pop r14
    pop r13
    pop r12
    ret





// void asm_fixed_point_float_mul(fixed_point_float_representation *first, fixed_point_float_representation *second, fixed_point_float_representation *result);
// new, fast variant
// asm_fixed_point_float_mul:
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
    cmp r12, 0
    je first_loop_end_V1
first_loop_start_V1:    
    cmp r13, 32
    je first_loop_end_V1

    test r12, 1
    jz first_loop_continue_V1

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
    
first_loop_continue_V1:
    inc r13
    shr r12
    jmp first_loop_start_V1

first_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 8]
    cmp r12, 0
    je second_loop_end_V1
second_loop_start_V1:    
    cmp r13, 64
    je second_loop_end_V1

    test r12, 1
    jz second_loop_continue_V1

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
    
second_loop_continue_V1:
    inc r13
    shr r12
    jmp second_loop_start_V1

second_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx]
    cmp r12, 0
    je third_loop_end_V1
third_loop_start_V1:    
    cmp r13, 64
    je third_loop_end_V1

    test r12, 1
    jz third_loop_continue_V1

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
    
third_loop_continue_V1:
    inc r13
    shr r12
    jmp third_loop_start_V1

third_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 16]
    mov r15, 0b10000000000000000000000000000000 // mask
    cmp r12, 0
    je fourth_loop_end_V1
fourth_loop_start_V1:    
    cmp r13, 64
    je fourth_loop_end_V1

    test r12, r15
    jz fourth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 1
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
fourth_loop_continue_V1:
    inc r13
    shr r15
    jmp fourth_loop_start_V1

fourth_loop_end_V1:


    mov r13, 0 // Counter
    mov r12, [rbx + 24]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
    cmp r12, 0
    je fifth_loop_end_V1
fifth_loop_start_V1:    
    cmp r13, 64
    je fifth_loop_end_V1

    test r12, r15
    jz fifth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 33
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
fifth_loop_continue_V1:
    inc r13
    shr r15
    jmp fifth_loop_start_V1

fifth_loop_end_V1:

    mov r13, 0 // Counter
    mov r12, [rbx + 32]
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
    cmp r12, 0
    je sixth_loop_end_V1
sixth_loop_start_V1:    
    cmp r13, 64
    je sixth_loop_end_V1

    test r12, r15
    jz sixth_loop_continue_V1

    // rdi fixed_point_float
    // rsi times
    // rdx fixed_point_float_result

    // mov rdi, rdi
    mov rdi, [rsp + 40]
    mov rsi, r13
    add rsi, 97
    mov rdx, r14
    call asm_right_shift_fixed_point_float_copy

    // rdi first
    // rsi second

    mov rdi, [rsp + 56]
    mov rsi, r14
    call asm_fixed_point_float_plus
    
sixth_loop_continue_V1:
    inc r13
    shr r15
    jmp sixth_loop_start_V1

sixth_loop_end_V1:

    add rsp, 64
    pop rbx
    pop r15
    pop r14
    pop r13
    pop r12
    ret    