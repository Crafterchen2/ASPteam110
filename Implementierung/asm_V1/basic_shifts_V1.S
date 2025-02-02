.intel_syntax noprefix

.global asm_right_shift_fixed_point_float_V1
.global asm_left_shift_fixed_point_float_V1

// void asm_right_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float);
asm_right_shift_fixed_point_float_V1:

    // Highest Bit First
    shr QWORD PTR [rdi]
    rcr QWORD PTR [rdi + 8]
    rcr QWORD PTR [rdi + 16]
    rcr QWORD PTR [rdi + 24]
    rcr QWORD PTR [rdi + 32]
    
    ret

//void asm_left_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float);
asm_left_shift_fixed_point_float_V1:

    // Lowest Bit First
    shl QWORD PTR [rdi + 32]
    mov rax, QWORD PTR [rdi + 32]
    rcl QWORD PTR [rdi + 24]
    mov rax, QWORD PTR [rdi + 24]
    rcl QWORD PTR [rdi + 16]
    mov rax, QWORD PTR [rdi + 16]
    rcl QWORD PTR [rdi + 8]
    mov rax, QWORD PTR [rdi + 8]
    rcl QWORD PTR [rdi]
    mov rax, QWORD PTR [rdi + 0]
    
    ret    