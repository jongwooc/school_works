#---------------------------------------------------------
# 
#  Project #3: Drawing grid lines in an image
#
#  April 30, 2018
#
#  Jin-Soo Kim (jinsoo.kim@snu.ac.kr)
#  Systems Software & Architecture Laboratory
#  Dept. of Computer Science and Engineering
#  Seoul National University
#
#---------------------------------------------------------


.text
	.align 4
.globl _bmp_grid
_bmp_grid:
//.globl bmp_grid
//.type bmp_grid,@function
//bmp_grid:
	#------------------------------------------------------------
	# Use %rax, %rbx, %rcx, %rdx, %rsi, and %rdi registers only
	#	imgptr is in %rdi
	#	width  is in %rsi
	#	height is in %rdx
	#   gap	   is in %rcx
    #   free            %rax    %rbx
	#------------------------------------------------------------

	# --> FILL HERE <--
    pushq %rbx
    movq %rsi, %rax
    andq $3, %rax
    leaq (%rsi, %rsi, 2), %rsi
    addq %rax, %rsi
    imulq %rsi, %rdx    #rdx = 720000
    subq %rax,%rsi
    pushq %rdi          #rdi = start_point
    xorq %rax, %rax
    xorq %rbx, %rbx



.width_gap_init:
    popq %rdi
    pushq %rdi
    addq %rdx, %rdi
    subq %rax, %rdi


    movq %rsi, %rax
addq $3, %rax
andq $-4, %rax
    subq %rax, %rdi
    xorq %rax, %rax

.width_line:
    movw $0x0000, (%rax,%rdi)
    movb $0xff, 2(%rax,%rdi)
    addq $3, %rax

    cmpq %rax, %rsi
    jg .width_line

    incq %rbx           # rbx+1
    movq %rbx, %rax     #rax = rbx
pushq %rbx
    imulq %rcx, %rax    #rax = rax * gap
movq %rsi, %rbx
addq $3, %rbx
andq $-4, %rbx
    imulq %rbx, %rax    #rax = rax * width
popq %rbx
    cmpq %rax, %rdx
    jg .width_gap_init

    popq %rdi
    pushq %rdi

    xorq %rax, %rax
    xorq %rbx, %rbx

.height_line:
    movw $0x0000, (%rax,%rdi)
pushq %rbx
    movb $0xff, 2(%rax,%rdi)
movq %rsi, %rbx
addq $3, %rbx
andq $-4, %rbx
    addq %rbx, %rax
popq %rbx
    cmpq %rax, %rdx
    jg  .height_line

    incq %rbx
    movq %rbx, %rax
    imulq $3, %rax
    imulq %rcx, %rax

    cmpq %rax, %rsi
    jg .height_line

    #------------------------------------------------------------
    popq %rdi
    popq %rbx
	ret
