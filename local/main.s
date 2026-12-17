	.build_version macos, 11, 0	sdk_version 27, 0
	.section	__TEXT,__text,regular,pure_instructions
	.intel_syntax noprefix
	.globl	_main                           ## -- Begin function main
	.p2align	4
_main:                                  ## @main
	.cfi_startproc
## %bb.0:
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset rbp, -16
	mov	rbp, rsp
	.cfi_def_cfa_register rbp
	mov	dword ptr [rbp - 4], 0
	mov	dword ptr [rbp - 8], 1
	mov	dword ptr [rbp - 12], 3
	
	imul	eax, dword ptr [rbp - 8], 3
	add	eax, 3
	add	eax, dword ptr [rbp - 12]
	mov	dword ptr [rbp - 16], eax
	mov	eax, dword ptr [rbp - 16]
	pop	rbp
	ret
	.cfi_endproc
                                        ## -- End function
.subsections_via_symbols
