start:
addi x1, x0, 64
addi x2, x0, 8
addi x3, x0, 1
addi x4, x0, 2
addi x5, x0, 3
addi x6, x0, 4
sw x3, 0(x1)
sw x4, 4(x1)
sw x5, 8(x1)
sw x6, 12(x1)
lw x7, 0(x1)
lw x8, 4(x1)
add x9, x7, x8
sub x10, x9, x3
and x11, x9, x10
or x12, x9, x10
xor x13, x9, x10
sll x14, x3, x2
srl x15, x14, x3
sra x16, x14, x3
loop:
slti x17, x10, 20
beq x17, x0, done
addi x10, x10, -1
bne x10, x3, loop
jal x0, exit
done:
sltiu x18, x10, 10
jalr x0, x1, 0
exit:
jal x0, exit
