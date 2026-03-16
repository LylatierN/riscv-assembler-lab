boot:
addi x1, x0, 256
addi x2, x0, 0
addi x3, x0, 1
addi x4, x0, 2
addi x5, x0, 3
addi x6, x0, 4
addi x7, x0, 5
addi x8, x0, 6
addi x9, x0, 7
addi x10, x0, 8
addi x11, x0, 9
addi x12, x0, 10
addi x13, x0, 11
addi x14, x0, 12
addi x15, x0, 13
addi x16, x0, 14
addi x17, x0, 15
addi x18, x0, 16
addi x19, x0, 17
addi x20, x0, 18
addi x21, x0, 19
addi x22, x0, 20
addi x23, x0, 21
addi x24, x0, 22
addi x25, x0, 23
addi x26, x0, 24
addi x27, x0, 25
addi x28, x0, 26
addi x29, x0, 27
addi x30, x0, 28
addi x31, x0, 29
sw x3, 0(x1)
sw x4, 4(x1)
sw x5, 8(x1)
sw x6, 12(x1)
sw x7, 16(x1)
sw x8, 20(x1)
sw x9, 24(x1)
sw x10, 28(x1)
sw x11, 32(x1)
sw x12, 36(x1)
sw x13, 40(x1)
sw x14, 44(x1)
sw x15, 48(x1)
sw x16, 52(x1)
sw x17, 56(x1)
sw x18, 60(x1)
lb x3, 0(x1)
lbu x4, 4(x1)
lh x5, 8(x1)
lhu x6, 12(x1)
lw x7, 16(x1)
lw x8, 20(x1)
lw x9, 24(x1)
lw x10, 28(x1)
lw x11, 32(x1)
lw x12, 36(x1)
add x13, x7, x8
sub x14, x9, x10
and x15, x13, x14
or x16, x13, x14
xor x17, x13, x14
sll x18, x3, x4
srl x19, x18, x3
sra x20, x18, x3
slt x21, x15, x16
sltu x22, x16, x15
addi x23, x22, -7
andi x24, x23, 63
ori x25, x24, 128
xori x26, x25, 9
slti x27, x26, 200
sltiu x28, x26, 255
slli x29, x3, 3
srli x30, x25, 2
srai x31, x23, 1
outer:
beq x27, x0, outer_done
addi x27, x27, -1
bne x27, x3, inner_setup
jal x0, outer
inner_setup:
addi x2, x2, 1
blt x2, x4, inner_loop
bge x2, x4, reset_inner
inner_loop:
bltu x5, x25, less_unsigned
bgeu x25, x5, greater_unsigned
less_unsigned:
add x6, x6, x3
sub x7, x7, x3
and x8, x8, x25
or x9, x9, x26
xor x10, x10, x27
jal x0, branch_merge
greater_unsigned:
sll x11, x11, x3
srl x12, x12, x3
sra x13, x13, x3
slti x14, x14, 300
sltiu x15, x15, 301
branch_merge:
sb x6, 64(x1)
sh x7, 66(x1)
sw x8, 68(x1)
lb x16, 64(x1)
lh x17, 66(x1)
lw x18, 68(x1)
beq x16, x17, equal_path
bne x17, x18, notequal_path
equal_path:
addi x19, x19, 5
jal x0, step_done
notequal_path:
addi x20, x20, -5
step_done:
addi x21, x21, 1
blt x21, x22, inner_loop
reset_inner:
addi x21, x0, 0
addi x22, x22, -1
bge x22, x3, outer
outer_done:
jal x5, helper
post_helper:
addi x23, x23, 1
addi x24, x24, 2
addi x25, x25, 3
addi x26, x26, 4
addi x27, x27, 5
addi x28, x28, 6
addi x29, x29, 7
addi x30, x30, 8
addi x31, x31, 9
beq x23, x24, tail_a
bne x24, x25, tail_b
tail_a:
jal x0, final_tail
tail_b:
jal x0, final_tail
helper:
addi x6, x6, 10
addi x7, x7, 11
addi x8, x8, 12
addi x9, x9, 13
jalr x0, x5, 0
final_tail:
jal x0, final_tail
