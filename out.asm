global _start 
_start:
	mov rax, 11
	push rax
	mov rax, 45
	push rax
	mov rax, 34
	push rax
	mov rax, 55
	push rax
	push QWORD [ rsp + 24]
	mov rax, 60
	pop rdi
	syscall
	mov rax, 60
	mov rdi, 0
	syscall
