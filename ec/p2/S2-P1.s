# ---------------------------------------------------
#              SIN OPTIMIZAR (66 ciclos)
# ---------------------------------------------------

.text
.globl main

main:
    la $t0, array
    la $t1, count
    lw $t1, 0($t1)
    addi $t2, $0, 1
    addi $t0, $t0, 20

Loop:
    lw $t3, 0($t0)
    add $t3, $t3, $t2
    sw $t3, 0($t0)
    addi $t1, $t1, -1
    addi $t0, $t0, -4
    bne $t1, $0, Loop

fin:
    addi $v0,$0,10
    syscall

# segmento de datos
.data
array: .word 3, 4, 9, 8, 5, 1
count: .word 6


# ---------------------------------------------------
#                OPTIMIZADO (54 ciclos)
# ---------------------------------------------------

.text
.globl main

main:
    la $t0, array
    la $t1, count
    lw $t1, 0($t1)
    addi $t2, $0, 1
    addi $t0, $t0, 20

Loop:
    lw $t3, 0($t0)
    addi $t1, $t1, -1 # Instruccion colocada aqui
    add $t3, $t3, $t2
    sw $t3, 0($t0)
    # Instruccion eliminada de aqui
    addi $t0, $t0, -4
    bne $t1, $0, Loop
  
fin:
    addi $v0,$0,10 
    syscall

# segmento de datos
.data
array: .word 3, 4, 9, 8, 5, 1
count: .word 6


# ---------------------------------------------------
#                      PREGUNTAS
# ---------------------------------------------------

# La instruccion movida fue: addi $t1, $t1, -1

# Array original:   3, 4,  9, 8, 5, 1
# Array modificado: 4, 5, 10, 9, 6, 2


# # ¿Sería legal adelantar addi $t0, $t0, -4 por delante de sw $t3, 0($t0)? 

# No sería legal principalmente porque esto provocaría que el sw este
# guardando el resultado de sumar 1 en una posición incorrecta en el array
# en cada iteración, ademas de que en la última iteración, se accedería a
# una posición no válida (-4).

# # ¿Qué habría que cambiar en el sw para que fuese válido?

# Con cambiar el sw $t3, 0($t0) a $t3, 4($t0) se contrarrestaría esa
# resta que se hace en cada iteración, corrigiendo el acceso.