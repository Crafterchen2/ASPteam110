.intel_syntax noprefix
.global gamma_correct
# MAX_BRIGHNESS = 255
# input image is net PPM and output is net PGM

gamma_correct:
    # INPUT:
    # const uint8_t* img    = rdi
    # size_t width          = rsi
    # size_t height         = rdx
    # float a               = xmm0
    # float b               = xmm1
    # float c               = xmm2
    # float gamma           = xmm3
    # uint8_t* result       = rcx

    push rdi
    push rsi
    push rdx
    push rcx
    push r12
    sub rsp, 16         # 
    movdqu [rsp], xmm0  # push xmm0
    sub rsp, 16             # 
    movdqu [rsp], xmm1      # push xmm1 
    sub rsp, 16         # 
    movdqu [rsp], xmm2  # push xmm2
    sub rsp, 16             # 
    movdqu [rsp], xmm3      # push xmm3


    # convert the image to grey scale
    call .convert_to_grey

    movdqu [rsp], xmm3      # pop xmm3
    add rsp, 16             # 
    movdqu [rsp], xmm2  # pop xmm2
    add rsp, 16         # 
    movdqu [rsp], xmm1      # pop xmm1 
    add rsp, 16             # 
    movdqu [rsp], xmm0  # pop xmm0
    add rsp, 16         # 
    pop r12
    pop rcx
    pop rdx
    pop rsi
    pop rdi

    # check for success
    cmp rax, -1
    je .Lerror
    
    # calculate how many pixels
    mov rax, rsi
    mul rdx

    push r12
    push r13
    push rbx

    mov r12, rax
    mov r13, rcx

    sub rsp, 512
    mov rax, 0
.Lzero_out:
    cmp rax, 32
    je .Lzero_out_finished
    mov QWORD PTR [rsp + rax * 8], 0
    inc rax
    jmp .Lzero_out
.Lzero_out_finished:
    # do actual correction
.L2:
    movzx r9D, BYTE PTR [r13]
    cvtsi2ss xmm0, r9D
    mov al, BYTE PTR [rsp + r9]
    cmp al, 0
    je .Lvalue_not_there

    mov bl, BYTE PTR [rsp + r9 + 256]
    mov BYTE PTR [r13], bl

    jmp .L2end

.Lvalue_not_there:
    # call pow
    mov rax, 255
    cvtsi2ss xmm5, rax
    divss xmm0, xmm5
    movsd xmm1, xmm3
    call asm_impl_custom_2
    mov rax, 255
    cvtsi2ss xmm4, rax
    mulss xmm0, xmm4
    cvtss2si rbx, xmm0
    mov BYTE PTR [r13], bl
    mov BYTE PTR [rsp + r9 + 256], bl
    mov BYTE PTR [rsp + r9], 1

.L2end:
    # increment the pixel
    add r13, 1 # (each pixel is one byte)

    # do the loop
    sub r12, 1 
    jnc .L2
    //sub rdx, 1
    //jnc .l2 # if rdx was 0 we are done
    jmp .Lende
.Lerror:
    mov rax, -1
    ret
.Lende:
    add rsp, 512
    pop rbx
    pop r13
    pop r12
    ret

.convert_to_grey:
    # INPUT:
    # const uint8_t* img    = rdi
    # size_t width          = rsi
    # size_t height         = rdx
    # float a               = xmm0
    # float b               = xmm1
    # float c               = xmm2
    # float gamma           = xmm3
    # uint8_t* result       = rcx

    # calculate the amount of pixel
    mov rax, rsi
    mul rdx

    # calculate a + b + c
    movdqu xmm4, xmm0
    addps xmm4, xmm1
    addps xmm4, xmm2

    # check that a+b+c != 0
    movq r9, xmm4
    cmp r9, 0
    je .Lerr

    # const uint8_t* img    = rdi
    # size_t width          = rsi
    # ammount_Pixel_High    = rdx
    # ammount_Pixel_Low     = rax
    # float a               = xmm0
    # float b               = xmm1
    # float c               = xmm2
    # float gamma           = xmm3
    # uint8_t* result       = rcx
    # float a+b+c           = xmm4

    # move a, b, c into one register
    pshufd xmm2, xmm2, 0b00000001
    pshufd xmm3, xmm3, 0b00000010
    addps xmm1, xmm2
    addps xmm1, xmm3
    # xmm1 |0|c|b|a|

    # iterate over all values
 .L1:
    # get the color components (movezx to ensure rest of register is 0)
    movzx r9D, BYTE PTR [rdi]
    cvtsi2ss xmm5, r9D
    movzx r9D, BYTE PTR [rdi + 1]
    cvtsi2ss xmm6, r9D
    movzx r9D, BYTE PTR [rdi + 2]
    cvtsi2ss xmm7, r9D
    # red   = xmm5
    # green = xmm6
    # blue  = xmm7

    # merge them into one register
    pshufd xmm6, xmm6, 0b00000001
    pshufd xmm7, xmm7, 0b00000010
    addps xmm5, xmm6
    addps xmm5, xmm7
    # xmm5 |0|b|g|r|

    # multiply a*R; b*G; c*B
    mulps xmm5, xmm1

    # sum all a*R + b*G + c*B
    haddps xmm1, xmm1
    haddps xmm1, xmm1

    # divide (a*R + b*G + c*B) / (a+b+c) = xmm5
    divss xmm5, xmm4

    # convert it back to int
    cvtss2si r9, xmm5

    # store it
    mov BYTE PTR [rcx], r9B

    # increment our current position in the image
    add rdi, 3 # we add 3 because each pixel consists of 3 Byte
    add rcx, 1 # also increment the result (by one since PGM only hase one byte per pixel)

    # do the loop
    sub rax, 1 
    jnc .L1 # if rax was 0 we need to decrement rdx
    sub rdx, 1
    jnc .L1 # if rdx was 0 we are done

    mov rax, 0
    jmp .Lend
.Lerr:
    mov rax, -1
.Lend:
    ret