.intel_syntax noprefix

.global asm_copy_fixed_point_float_V1

// void asm_copy_fixed_point_float(fixed_point_float_representation* fixed_point_float_to_copy, fixed_point_float_representation* fixed_point_float_result);
asm_copy_fixed_point_float_V1:

    mov rcx, QWORD PTR [rdi]
    mov QWORD PTR [rsi], rcx

    mov rcx, QWORD PTR [rdi + 8]
    mov QWORD PTR [rsi + 8], rcx

    mov rcx, QWORD PTR [rdi + 16]
    mov QWORD PTR [rsi + 16], rcx

    mov rcx, QWORD PTR [rdi + 24]
    mov QWORD PTR [rsi + 24], rcx

    mov rcx, QWORD PTR [rdi + 32]
    mov QWORD PTR [rsi + 32], rcx
    
    ret