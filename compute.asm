section .data

formulaConstant dd 255.0

section .text

default rel
bits 64

global compute

ROWSKIP equ 3000

; void compute(int* arr, float* farr, int rows, int cols, int stride)
; RCX = arr, RDX = farr, R8d = rows, R9d = cols

compute:

	; Save non-volatile registers data to be recalled later 
	PUSH rsi
	PUSH rdi
	PUSH r12
	PUSH r13

	; Get values from parameters
	MOV rsi, rcx  ; arr - Original values from array (Pointer)
	MOV rdi, rdx  ; farr - Stores array of computated results (Pointer)
	MOV r12d, r8d ; rows - Contains the amount of rows of array
	MOV r13d, r9d ;  - Contains the amount of columns of array

	; Counter for rows
	XOR ecx, ecx


; Checks number of loops for rows to check if ecx/counter is equal with row amount
ROW_LOOP: CMP ecx, r12d 
	jge DONE
	
	; Reset to count for columns
	 XOR edx, edx


; Checks number of loops for columns to check if ecx/counter is equal with row amount
COL_LOOP: CMP edx, r13d
	JGE NEXT_ROW

	JMP ARRAY_INDEX ; Start performing computation by getting array index


; Increments ecx to move onto the next row and jumps back to row_loop
NEXT_ROW: INC ecx
    JMP ROW_LOOP



; Gets the current index for the 2D array (i, j) with the ROWSKIP constant
ARRAY_INDEX: MOV eax, ecx
	IMUL eax, ROWSKIP
	add eax, edx


; Computes the value of the pixel value with the given formula from the specs
COMPUTE_VALUE: CVTSI2SS xmm0, dword [rsi + rax * 4] ; Convert the pixel value in rsi from scalar to single precision floating point and move it to XMM0

	DIVSS xmm0, [formulaConstant] ; Divide with the formula constant or 255 which is stored in section .data

	MOVSS [rdi + rax * 4], xmm0 ; Move back the computated value to RDI index as that will store the computated results
	

; Increments edx to move onto the next column and jumps back to col_loop
NEXT_COLUMN: INC edx
    JMP COL_LOOP


; Finish function by popping data from stack back into the original registers due to them being non-volatile 
DONE:
	POP r13
	POP r12
	POP rdi
	POP rsi
	ret
