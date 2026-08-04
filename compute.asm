section .data

	msg db "Hello World",0

section .text

default rel
bits 64

global compute

extern printf

compute:
	
	sub rsp, 8*5
	lea rcx, [msg]
	call printf
	add rsp, 8*5

	xor rax,rax
	ret