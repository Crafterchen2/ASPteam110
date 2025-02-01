.intel_syntax noprefix
.global gamma_correct_V2
.global myPow
# MAX_BRIGHNESS = 255
# input image is net PPM and output is net PGM

gamma_correct_V2:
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
    je .error
    
    # calculate how many pixels
    mov rax, rsi
    mul rdx

    # do actual correction
    .l2:
    movzx r9D, BYTE PTR [rcx]
    cvtsi2ss xmm0, r9D

    push rax
    push rbx
    push rdi
    push rsi
    push rdx
    push rcx
    push r12
    push r13
    push r14
    sub rsp, 16         # 
    movdqu [rsp], xmm0  # push xmm0
    sub rsp, 16             # 
    movdqu [rsp], xmm1      # push xmm1 
    sub rsp, 16         # 
    movdqu [rsp], xmm2  # push xmm2
    sub rsp, 16             # 
    movdqu [rsp], xmm3      # push xmm3
    sub rsp, 16         # 
    movdqu [rsp], xmm4  # push xmm4

    # call pow
    mov r13, rcx
    mov r12, 255
    cvtsi2ss xmm5, r12
    divss xmm0, xmm5
    movsd xmm1, xmm3
    call asm_impl_custom_2
    mov r12, 255
    cvtsi2ss xmm4, r12
    mulss xmm0, xmm4
    cvtss2si rbx, xmm0
    mov BYTE PTR [r13], bl

    movdqu [rsp], xmm4  # pop xmm4
    add rsp, 16         # 
    movdqu [rsp], xmm3      # pop xmm3
    add rsp, 16             # 
    movdqu [rsp], xmm2  # pop xmm2
    add rsp, 16         # 
    movdqu [rsp], xmm1      # pop xmm1 
    add rsp, 16             # 
    movdqu [rsp], xmm0  # pop xmm0
    add rsp, 16         #
    pop r14
    pop r13
    pop r12
    pop rcx
    pop rdx
    pop rsi
    pop rdi
    pop rbx
    pop rax


    .l2end:
    # increment the pixel
    add rcx, 1 # (each pixel is one byte)

    # do the loop
    sub rax, 1 
    jnc .l2 # if rax was 0 we need to decrement rdx
    //sub rdx, 1
    //jnc .l2 # if rdx was 0 we are done
    jmp .ende
    .error:
    mov rax, -1
    .ende:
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
    cvtss2si r9, xmm4
    cmp r9, 0
    je .err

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

    # iterate over all values
    .l1:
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

    # multiply a*R; b*G; c*B
    mulss xmm5, xmm0
    mulss xmm6, xmm1
    mulss xmm7, xmm2

    # sum all a*R + b*G + c*B
    addss xmm5, xmm6
    addss xmm5, xmm7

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
    jnc .l1 # if rax was 0 we need to decrement rdx
    sub rdx, 1
    jnc .l1 # if rdx was 0 we are done

    mov rax, 0
    jmp .end
    .err:
    mov rax, -1
    .end:
ret

myPow:
    # INPUT:
    # float a = xmm0
    # float b = xmm1
    # 
    # RETURN:
    # a^b = xmm0

    

ret