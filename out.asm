section .data
    newline db 10, 0
section .bss
    print_buffer resb 32
section .text
global _start
_start:
    mov rax, 5
    push rax
    mov rax, 8
    push rax
    mov rax, 11
    push rax
    pop rax
    pop rbx
    add rax, rbx
    push rax
    pop rax
    pop rbx
    add rax, rbx
    push rax
    mov rax, 6
    push rax
    push QWORD [rsp + 0]
    pop rax
    ; Print integer in rax
    mov rbx, rax
    mov rdi, print_buffer
    add rdi, 30
    mov byte [rdi+1], 10
    mov byte [rdi+2], 0
    test rbx, rbx
    jnz label0
    mov byte [rdi], '0'
    mov rsi, rdi
    mov rdx, 2
    jmp label2
label0:
    mov rax, rbx
    xor rdx, rdx
    mov rcx, 10
    div rcx
    add rdx, '0'
    mov [rdi], dl
    dec rdi
    mov rbx, rax
    test rbx, rbx
    jnz label0
    inc rdi
    mov rsi, rdi
    mov rdx, print_buffer
    add rdx, 32
    sub rdx, rdi
label2:
    mov rax, 1
    mov rdi, 1
    syscall
    push QWORD [rsp + 8]
    mov rax, 60
    pop rdi
    syscall
