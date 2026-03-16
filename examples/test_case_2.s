entry:
addi x1, x0, 128
addi x2, x0, 16
addi x3, x0, 0
addi x4, x0, 1
addi x5, x0, 2
addi x6, x0, 3
addi x7, x0, 4
addi x8, x0, 5
addi x9, x0, 6
addi x10, x0, 7
sw x4, 0(x1)
sw x5, 4(x1)
sw x6, 8(x1)
sw x7, 12(x1)
sw x8, 16(x1)
sw x9, 20(x1)
sw x10, 24(x1)
lb x11, 0(x1)
lbu x12, 4(x1)
lh x13, 8(x1)
lhu x14, 12(x1)
lw x15, 16(x1)
add x16, x11, x12
sub x17, x13, x14
and x18, x16, x17
or x19, x16, x17
xor x20, x16, x17
slt x21, x18, x19
sltu x22, x19, x18
sll x23, x4, x5
srl x24, x23, x4
sra x25, x23, x4
addi x26, x25, -8
andi x27, x26, 15
ori x28, x27, 32
xori x29, x28, 3
slti x30, x29, 50
sltiu x31, x29, 100
slli x3, x4, 2
srli x4, x28, 1
srai x5, x26, 2
loop_a:
beq x30, x0, after_a
addi x30, x30, -1
jal x0, loop_a
after_a:
bne x31, x0, loop_b
addi x31, x31, 1
loop_b:
blt x3, x4, lt_path
bge x4, x3, ge_path
lt_path:
bltu x5, x28, unsigned_path
jal x0, end_case
ge_path:
bgeu x28, x5, unsigned_path
jal x0, end_case
unsigned_path:
sh x29, 28(x1)
sb x27, 30(x1)
sw x26, 32(x1)
jal x6, finish
finish:
jalr x0, x6, 0
end_case:
jal x0, end_case
