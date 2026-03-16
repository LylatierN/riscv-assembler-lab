# RISC-V Assembler Lab

A modular two-pass assembler for a subset of RV32I.

## Supported instructions

- R-type: `add`, `sub`, `and`, `or`, `xor`, `sll`, `srl`, `sra`, `slt`, `sltu`
- I-type: `addi`, `andi`, `ori`, `xori`, `slti`, `sltiu`, `slli`, `srli`, `srai`
- Memory: `lb`, `lbu`, `lh`, `lhu`, `lw`, `sb`, `sh`, `sw`
- Control: `beq`, `bne`, `blt`, `bge`, `bltu`, `bgeu`, `jal`, `jalr`

## Build

```sh
make assembler
```

## Run

```sh
./assembler examples/test_case_1.s examples/test_case_1.hex
```

Each output line is one 32-bit instruction encoded as 8 hexadecimal digits.

## Tests

```sh
make run-tests
```

## Example dumps

```sh
make example-dumps
```


this is a part of course 01219222 Intro to computer system
