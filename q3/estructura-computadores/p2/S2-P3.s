
# Ya optimizado

.data
n: .word 8
a: .float 1, 2, 3, 4, 5, 6, 7, 8
b: .float 8, 7, 6, 5, 4, 3, 2, 1

.text
.globl main

main:
  la $t0, n
  lw $t0, 0($t0)
  la $t1, a
  la $t2, b

Loop:
  lwc1 $f0, 0($t1)
  lwc1 $f4, 0($t2)
  mul.s $f2, $f0, $f0
  mul.s $f6, $f4, $f4
  addi $t1, $t1, 4
  addi $t2, $t2, 4
  addi $t0, $t0, -1
  swc1 $f2, -4($t1)
  swc1 $f6, -4($t2)
  bne $t0, $0, Loop

fin:
  addi $v0, $0, 10
  syscall
