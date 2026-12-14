.data
  N: .word 10
  v1: .float 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
  v2: .float 1, 2, 3, 1, 2, 3, 1, 2, 3, 1
  
.text
.globl main

main:
  la $t0, N
  lw $t0, 0($t0)
  la $a1, v1
  la $a2, v2
  
Loop:
  lwc1 $f2, 0($a1)
  lwc1 $f4, 0($a2)
  mul.s $f2, $f2, $f4
  swc1 $f2, 0($a2)
  addi $a1, $a1, 4
  addi $a2, $a2, 4
  addi $t0, $t0, -1
  bne $t0, $0, Loop
  
end:

  addi $v0, $0, 10
  syscall



# OPTIMIZADO


# 152 ciclos de inicio
# XXX ciclos optimizado

.data
N: .word 5
v1: .float 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
v2: .float 1, 2, 3, 1, 2, 3, 1, 2, 3, 1

.text
.globl main

main:
  la $t0, N
  lw $t0, 0($t0)
  la $a1, v1
  la $a2, v2

Loop:

  lwc1 $f2, 0($a1)
  lwc1 $f4, 0($a2)

  lwc1 $f3, 4($a1)
  lwc1 $f5, 4($a2)

  mul.s $f2, $f2, $f4
  mul.s $f3, $f3, $f5

  addi $t0, $t0, -1 # Contador

  addi $a2, $a2, 8
  addi $a1, $a1, 8

  swc1 $f2, -8($a2)
  swc1 $f3, -4($a2)


  bne $t0, $0, Loop

end:
  addi $v0, $0, 10
  syscall
