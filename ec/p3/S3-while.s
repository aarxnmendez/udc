# Suma los elementos de a hasta encontrar un 0 y guarda la suma en s
# Configuración: segmentado básico, salto retardado

.text
.globl main

main:
  la $t0, a
  la $t4, s
  addi $t2, $0, 0

Loop:
  lw $t3, 0($t0)
  add $t2, $t2, $t3
  addi $t0, $t0, 4
  bne $t3, $0, Loop
  nop

fin:
  sw $t2, 0($t4)
  addi $v0, $0, 10
  syscall

.data
  a: .word 3, 4, 9, 8, 5, 1, 7, 2, 0, 6
  s: .word 0
