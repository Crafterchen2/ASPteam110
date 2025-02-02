.intel_syntax noprefix

.global asm_impl_custom_2

// float asm_impl_custom_2(float base, float exponent);
asm_impl_custom_2:
    push r12
    push r13
    push r14
    push r15
    push rbx
    sub rsp, 200
    movq r14, xmm0
    movq r12, xmm1

    // [rsp + 160]  => temp2
    // [rsp + 120]  => temp
    // [rsp + 80]   => base
    // [rsp + 40]   => exponent
    // [rsp]        => result
    movq xmm0, r14
    lea rdi, [rsp + 80]
    call asm_convert_to_fixed_point

    movq xmm0, r12
    lea rdi, [rsp + 40]
    call asm_convert_to_fixed_point

    //jmp asm_impl_custom_2_sixth_loop_end


    // set result to value 1
    xor rcx, rcx
    mov [rsp], rcx
    mov [rsp + 8], rcx
    mov rax, 4294967296 // Magic number to set the correct bit to represent value 1
    mov QWORD PTR [rsp + 16], rax
    mov [rsp + 24], rcx
    mov [rsp + 32], rcx

    mov r13, 1 // counter
    // move high 32 bits from the exponent middle bits
    mov r12, [rsp + 56]
    shr r12, 32

.Lasm_impl_custom_2_first_loop_start:
    cmp r13, 33
    je .Lasm_impl_custom_2_first_loop_end

    test r12, 1    
    jz .Lasm_impl_custom_2_first_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_first_loop_continue:
    inc r13
    shr r12
    jmp .Lasm_impl_custom_2_first_loop_start
.Lasm_impl_custom_2_first_loop_end:



    // jmp asm_impl_custom_2_sixth_loop_end



    mov r13, 0 // counter
    mov r12, [rsp + 48] // exponent high bits
.Lasm_impl_custom_2_second_loop_start:
    cmp r13, 64
    je .Lasm_impl_custom_2_second_loop_end

    test r12, 1    
    jz .Lasm_impl_custom_2_second_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    add rsi, 32
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_second_loop_continue:
    inc r13
    shr r12
    jmp .Lasm_impl_custom_2_second_loop_start
.Lasm_impl_custom_2_second_loop_end:

    mov r13, 0 // counter
    mov r12, [rsp + 40] // exponent very high bits
.Lasm_impl_custom_2_third_loop_start:
    cmp r13, 64
    je .Lasm_impl_custom_2_third_loop_end

    test r12, 1
    jz .Lasm_impl_custom_2_third_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    add rsi, 96
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_third_loop_continue:
    inc r13
    shr r12
    jmp .Lasm_impl_custom_2_third_loop_start
.Lasm_impl_custom_2_third_loop_end:


    mov r13, 0
    mov r12, [rsp + 56] // middle bits
    mov r15, 0b100000000000000000000000000000000 // mask
.Lasm_impl_custom_2_fourth_loop_start:
    cmp r13, 33
    je .Lasm_impl_custom_2_fourth_loop_end

    test r12, r15
    jz .Lasm_impl_custom_2_fourth_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    neg rsi
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_fourth_loop_continue:
    inc r13
    shr r15
    jmp .Lasm_impl_custom_2_fourth_loop_start

.Lasm_impl_custom_2_fourth_loop_end:

    mov r13, 0
    mov r12, [rsp + 64] // middle bits
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
.Lasm_impl_custom_2_fifth_loop_start:
    cmp r13, 64
    je .Lasm_impl_custom_2_fifth_loop_end

    test r12, r15
    jz .Lasm_impl_custom_2_fifth_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    neg rsi
    sub rsi, 32
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_fifth_loop_continue:
    inc r13
    shr r15
    jmp .Lasm_impl_custom_2_fifth_loop_start

.Lasm_impl_custom_2_fifth_loop_end:

    mov r13, 0
    mov r12, [rsp + 72] // middle bits
    mov r15, 0b1000000000000000000000000000000000000000000000000000000000000000 // mask
.Lasm_impl_custom_2_sixth_loop_start:
    cmp r13, 64
    je .Lasm_impl_custom_2_sixth_loop_end

    test r12, r15
    jz .Lasm_impl_custom_2_sixth_loop_continue

    lea rdi, [rsp + 80] // base
    mov rsi, r13 // counter
    neg rsi
    sub rsi, 96
    lea rdx, [rsp + 120] // temp
    call asm_impl_custom_multiple_power_of_two

    // zero out temp2
    xor rcx, rcx
    mov [rsp + 160], rcx
    mov [rsp + 168], rcx
    mov [rsp + 176], rcx
    mov [rsp + 184], rcx
    mov [rsp + 192], rcx

    lea rdi, [rsp] // result
    lea rsi, [rsp + 120] // temp
    lea rdx, [rsp + 160] // temp2
    call asm_fixed_point_float_mul

    lea rdi, [rsp + 160] // temp2
    lea rsi, [rsp] // result
    call asm_copy_fixed_point_float

.Lasm_impl_custom_2_sixth_loop_continue:
    inc r13
    shr r15
    jmp .Lasm_impl_custom_2_sixth_loop_start

.Lasm_impl_custom_2_sixth_loop_end:

    lea rdi, [rsp]
    call asm_convert_to_normal_float
    //jmp end

    movq rax, xmm0
    shr r14, 31
    shl r14, 31
    or rax, r14
    movq xmm0, rax

.Lend:

    add rsp, 200
    pop rbx
    pop r15
    pop r14
    pop r13
    pop r12
    ret