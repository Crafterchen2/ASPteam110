.intel_syntax noprefix

.global asm_right_shift_fixed_point_float
.global asm_left_shift_fixed_point_float
.global asm_copy_fixed_point_float

// void asm_right_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float);
asm_right_shift_fixed_point_float:

    // Move Pointer in RAX
    mov rax, rcx // For Windows
    //mov rax, rdi // For Linux

    // Highest Bit First
    // shr QWORD [rax] not working??? WHY???
    mov rcx, [rax]
    shr rcx
    mov [rax], rcx
    mov rcx, [rax + 8]
    rcr rcx // rcr rotates CF in and saves the outshifted bit in CF
    mov [rax + 8], rcx 
    mov rcx, [rax + 16]
    rcr rcx // rcr rotates CF in and saves the outshifted bit in CF
    mov [rax + 16], rcx
    mov rcx, [rax + 24]
    rcr rcx // rcr rotates CF in and saves the outshifted bit in CF
    mov [rax + 24], rcx
    mov rcx, [rax + 32]
    rcr rcx // rcr rotates CF in and saves the outshifted bit in CF
    mov [rax + 32], rcx
    
    ret

//void asm_left_shift_fixed_point_float(fixed_point_float_representation* fixed_point_float);
asm_left_shift_fixed_point_float:

    // Move Pointer in RAX
    mov rax, rcx // For Windows
    //mov rax, rdi // For Linux

    // Lowest Bit First
    mov rcx, [rax + 32]
    shl rcx
    mov [rax + 32], rcx
    mov rcx, [rax + 24]
    rcl rcx // rcl rotates CF in and saves the outshifted bit in CF
    mov [rax + 24], rcx 
    mov rcx, [rax + 16]
    rcl rcx // rcl rotates CF in and saves the outshifted bit in CF
    mov [rax + 16], rcx
    mov rcx, [rax + 8]
    rcl rcx // rcl rotates CF in and saves the outshifted bit in CF
    mov [rax + 8], rcx
    mov rcx, [rax]
    rcl rcx // rcl rotates CF in and saves the outshifted bit in CF
    mov [rax], rcx
    
    ret

// void asm_copy_fixed_point_float(fixed_point_float_representation* fixed_point_float_to_copy, fixed_point_float_representation* fixed_point_float_target);
asm_copy_fixed_point_float:
    mov rax, rcx // For Windows
    //mov rax, rdi // For Linux

    
    ret