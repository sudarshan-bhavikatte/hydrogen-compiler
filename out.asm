global _start
_start:
    mov rax, 1
    push rax
    push QWORD [rsp + 0]
    pop rax
    test rax, rax
    jz label0
    mov rax, 10
    push rax
    push QWORD [rsp + 0]
    pop rax
    test rax, rax
    jz label1
    mov rax, 77
    push rax
    mov rax, 60
    pop rdi
    syscall
label1:
    mov rax, 88
    push rax
    mov rax, 60
    pop rdi
    syscall
label0:
    mov rax, 0
    push rax
    mov rax, 60
    pop rdi
    syscall
