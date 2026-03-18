.586
.model flat, stdcall
includelib kernel32.lib
includelib libucrt.lib
includelib BASLib.lib

concatstr proto: dword, :dword
copystr proto: dword, :dword
isnegative proto: sdword
getsum proto: sdword, :sdword
getmax proto: sdword, :sdword
outstr proto: dword
outint proto: sdword
ExitProcess proto: dword

.stack 4096

.const
    errorOverflow    byte    "Error: Overflow has been reached", 0
    errorDivisionByZero    byte    "Error: division by zero", 0
    errorUnsignedNumber    byte    "Error: The unsigned number must be greater than 0", 0
    L0    byte    5
    L1    sdword    1
    L2    byte    10
    L3    byte    5
    L4    byte    "Hello, ", 0
    L5    byte    2
    L6    byte    5
    L7    byte    "Hello", 0
    L8    byte    "world!!!", 0
    L9    byte    2
    L10    byte    20
    L11    sdword    10
    L12    sdword    1
    L13    byte    "Control example:", 0
    L14    sdword    0

.data
    z_opn    sdword    0
    c_opl    byte    255 dup(0)
    x_main    byte    0
    y_main    byte    0
    z_main    byte    0
    no_main    sdword    0
    nt_main    sdword    0
    nth_main    sdword    0
    flag_main    byte    0
    la_main    byte    255 dup(0)
    lb_main    byte    255 dup(0)
    lc_main    byte    255 dup(0)
    ld_main    byte    255 dup(0)

.code
overflow:
    push offset errorOverflow
    call outstr
    push 1
    call ExitProcess

division_by_zero:
    push offset errorDivisionByZero
    call outstr
    push 1
    call ExitProcess

unsigned_number:
    push offset errorUnsignedNumber
    call outstr
    push 1
    call ExitProcess

opn proc, x: sdword, y: sdword
    push x
    push x
    pop eax
    cmp eax, 255
    jg notWithNumber0
    cmp eax, 0
    jl notWithNumber0
    not al
    push eax
    jmp continueExecution0
    notWithNumber0:
    not eax
    push eax
    continueExecution0:
    push y
    pop ebx
    pop eax
    and eax, ebx
    push eax
    push y
    pop eax
    cmp eax, 255
    jg notWithNumber1
    cmp eax, 0
    jl notWithNumber1
    not al
    push eax
    jmp continueExecution1
    notWithNumber1:
    not eax
    push eax
    continueExecution1:
    pop ebx
    pop eax
    add eax, ebx
    jo overflow
    push eax
    pop eax
    cmp eax, 255
    jg notWithNumber2
    cmp eax, 0
    jl notWithNumber2
    not al
    push eax
    jmp continueExecution2
    notWithNumber2:
    not eax
    push eax
    continueExecution2:
    mov al, L0
    movzx eax, al
    push eax
    pop ebx
    pop eax
    add eax, ebx
    jo overflow
    push eax
    pop ebx
    pop eax
    imul eax, ebx
    jo overflow
    push eax
    pop eax
    neg eax
    push eax
    pop eax
    mov z_opn, eax
    mov eax, L1
    ret
opn endp

opl proc, a: dword, b: dword
    push b
    push a
    call concatstr
    push eax
    pop esi
    mov edi, offset c_opl
    copy_loop0:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop0
    mov eax, offset c_opl
    ret
opl endp

main proc
    mov al, L2
    movzx eax, al
    push eax
    pop eax
    mov no_main, eax
    mov al, L3
    movzx eax, al
    push eax
    pop eax
    neg eax
    push eax
    pop eax
    mov nt_main, eax
    push nt_main
    call isnegative
    push eax
    pop eax
    mov flag_main, al
    push offset L4
    pop esi
    mov edi, offset la_main
    copy_loop1:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop1
    mov al, L5
    movzx eax, al
    push eax
    pop eax
    cmp eax, 255
    jg overflow
    cmp eax, 0
    jl unsigned_number
    mov x_main, al
    mov al, L6
    movzx eax, al
    push eax
    pop eax
    cmp eax, 255
    jg overflow
    cmp eax, 0
    jl unsigned_number
    mov y_main, al
    push offset L7
    pop esi
    mov edi, offset lb_main
    copy_loop2:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop2
    push offset L8
    pop esi
    mov edi, offset lc_main
    copy_loop3:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop3
    cmp flag_main, 1
    jne continue_0

condition_0:
    mov al, x_main
    movzx eax, al
    push eax
    pop eax
    cmp eax, 255
    jg notWithNumber3
    cmp eax, 0
    jl notWithNumber3
    not al
    push eax
    jmp continueExecution3
    notWithNumber3:
    not eax
    push eax
    continueExecution3:
    mov al, y_main
    movzx eax, al
    push eax
    mov al, L9
    movzx eax, al
    push eax
    pop ebx
    pop eax
    imul eax, ebx
    jo overflow
    push eax
    pop ebx
    pop eax
    sub eax, ebx
    jo overflow
    push eax
    mov al, L10
    movzx eax, al
    push eax
    pop ebx
    pop eax
    sub eax, ebx
    jo overflow
    push eax
    pop eax
    cmp eax, 255
    jg overflow
    cmp eax, 0
    jl unsigned_number
    mov z_main, al
    push nt_main
    push no_main
    call opn
    push eax
    push no_main
    push L11
    call getsum
    push eax
    push nt_main
    push L12
    call getmax
    push eax
    pop ebx
    pop eax
    cmp ebx, 0
    je division_by_zero
    xor edx, edx
    idiv ebx
    push eax
    pop ebx
    pop eax
    add eax, ebx
    jo overflow
    push eax
    pop eax
    mov nth_main, eax
    push offset lc_main
    push offset lb_main
    call copystr
    push eax
    pop esi
    mov edi, offset lb_main
    copy_loop4:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop4
    push offset lb_main
    push offset la_main
    call opl
    push eax
    pop esi
    mov edi, offset ld_main
    copy_loop5:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copy_loop5

continue_0:
    push offset L13
    call outstr
    mov al, z_main
    movzx eax, al
    push eax
    call outint
    push nth_main
    call outint
    push offset ld_main
    call outstr
    push 0
    call ExitProcess
main endp

end main