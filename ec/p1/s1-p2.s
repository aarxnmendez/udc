  .data

  Num: .word 4
  v1: .float 0.5, 4.25, 5.0, 7.0
  result: .float 0.0

  .text
  .globl main

  main:
    la $t0, Num
    la $a0, v1
    la $s0, result
    lw $t0, 0($t0)
    lwc1 $f12, 0($s0)

  Loop:
    beq $t0, $0, End
    lwc1 $f0, 0($a0)
    mul.s $f1, $f0, $f0
    add.s $f12, $f12, $f1
    swc1 $f1, 0($a0)
    addi $a0, $a0, 4
    addi $t0, $t0, -1
    j Loop

  End:
    swc1 $f12, 0($s0)
    addi $v0, $0, 2
    syscall

    addi $v0, $0, 10
    syscall	
