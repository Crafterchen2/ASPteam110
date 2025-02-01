.intel_syntax noprefix

.global asm_need_left_shift
.global asm_need_right_shift
.global asm_convert_to_normal_float
.global asm_convert_to_fixed_point

// unsigned char asm_need_left_shift(fixed_point_float_representation* fixed_point_float);
asm_need_left_shift:
    mov rax, 1
    mov rdx, 0
    
    mov rcx, [rdi]
    cmp rcx, 0
    cmovne rax, rdx

    mov rcx, [rdi + 8]
    cmp rcx, 0
    cmovne rax, rdx

    mov rcx, [rdi + 16]
    shr rcx, 32
    cmp ecx, 0
    cmovne rax, rdx

    ret

// unsigned char asm_need_right_shift(fixed_point_float_representation* fixed_point_float);

asm_need_right_shift:
    mov rax, 0
    mov rdx, 1

    mov rcx, [rdi]
    cmp rcx, 0
    cmovne rax, rdx

    mov rcx, [rdi + 8]
    cmp rcx, 0
    cmovne rax, rdx

    mov rcx, [rdi + 16]
    shr rcx, 33
    cmp rcx, 0
    cmovne rax, rdx

    ret

// float asm_convert_to_normal_float(fixed_point_float_representation* fixed_point_float);
asm_convert_to_normal_float:
    push r12
    sub rsp, 48

    xor rax, rax
    or rax, [rdi]
    or rax, [rdi + 8]
    or rax, [rdi + 16]
    or rax, [rdi + 24]
    or rax, [rdi + 32]
    cmp rax, 0

    jne .Lasm_convert_to_normal_float_1

    movq xmm0, rax
    add rsp, 48
    pop r12
    ret

.Lasm_convert_to_normal_float_1:
    // [rsp] => temp
    // [rsp + 40] => fixed_point_float
    mov [rsp + 40], rdi

    lea rsi, [rsp]
    call asm_copy_fixed_point_float
    
    mov r12, 0
.Lasm_convert_to_normal_float_first_loop_start:
    lea rdi, [rsp]
    call asm_need_left_shift
    cmp rax, 0
    je .Lasm_convert_to_normal_float_first_loop_end

    dec r12
    lea rdi, [rsp]
    call asm_left_shift_fixed_point_float

    jmp .Lasm_convert_to_normal_float_first_loop_start

.Lasm_convert_to_normal_float_first_loop_end:

    // jmp asm_convert_to_normal_float_second_loop_end

.Lasm_convert_to_normal_float_second_loop_start:
    lea rdi, [rsp]
    call asm_need_right_shift
    cmp rax, 0
    je .Lasm_convert_to_normal_float_second_loop_end

    inc r12
    lea rdi, [rsp]
    call asm_right_shift_fixed_point_float

    jmp .Lasm_convert_to_normal_float_second_loop_start

.Lasm_convert_to_normal_float_second_loop_end:

    mov rdi, 0
    mov rsi, r12
    add rsi, 127
    mov rdx, [rsp + 16]
    shr rdx, 9
    and edx, 0x7FFFFF
    call asm_construct_float

    add rsp, 48
    pop r12
    ret




// void asm_convert_to_fixed_point(float f, fixed_point_float_representation* result);
asm_convert_to_fixed_point:
    push r15 
    push rbx 
    push r12 
    push r13 
    push r14 

    sub rsp, 32

    mov rbx, rdi // result

    // Set result to 1
    xor rcx, rcx
    mov [rbx], rcx
    mov [rbx + 8], rcx
    mov rax, 1
    shl rax, 32
    mov [rbx + 16], rax
    mov [rbx + 24], rcx
    mov [rbx + 32], rcx

    // Load addresses
    lea rdi, [rsp + 16]
    lea rsi, [rsp + 8]
    lea rdx, [rsp]
    call asm_deconstruct_float
    // Save Addresses in register
    mov r12, [rsp + 16] // sign
    mov r13, [rsp + 8] // exponent
    mov r14, [rsp] // fraction

    mov r15, r12
    add r15, r13
    add r15, r14
    cmp r15, 0
    jne .Lasm_convert_to_fixed_point_normal

    xor rcx, rcx
    mov [rbx + 16], rcx
    add rsp, 32

    pop r14
    pop r13
    pop r12
    pop rbx
    pop r15
    ret

.Lasm_convert_to_fixed_point_normal:
    sub r13, 127
    shl r14, 9
    add [rbx + 16], r14

    mov r15, 0 // counter
.Lasm_convert_to_fixed_point_first_for_start:
    cmp r13, 0
    jle .Lasm_convert_to_fixed_point_first_for_end
    dec r13

    mov rdi, rbx
    call asm_left_shift_fixed_point_float

    jmp .Lasm_convert_to_fixed_point_first_for_start

.Lasm_convert_to_fixed_point_first_for_end:

.Lasm_convert_to_fixed_point_second_for_start:
    cmp r13, 0
    jge .Lasm_convert_to_fixed_point_second_for_end
    inc r13

    mov rdi, rbx
    call asm_right_shift_fixed_point_float

    jmp .Lasm_convert_to_fixed_point_second_for_start

.Lasm_convert_to_fixed_point_second_for_end:

    add rsp, 32

    pop r14
    pop r13
    pop r12
    pop rbx
    pop r15
    ret