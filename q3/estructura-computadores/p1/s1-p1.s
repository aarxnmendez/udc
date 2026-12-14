.text
.globl main

main:
  la $t0, count
  la $t1, array1
  la $t2, array2

  lw $t0, 0($t0)

Loop:
  lw $t3, 0($t1)
  lw $t4, 0($t2)

  add $t3, $t3, $t4
  sw $t3, 0($t1)

  addi $t1, $t1, 4
  addi $t2, $t2, 4

  addi $t0, $t0, -1
  bne $t0, $0, Loop

fin:
  addi $v0, $0, 10
  syscall

# segmento de datos
.data
array1: .word 3, 4, 9, 8, 5, 1
array2: .word 3, 4, 9, 8, 5, 1
count: .word 6


# fin

# Analiza el código

# Recuerda lo que hace cada instrucción. ¿Cuál es la diferencia entre add, lw y sw?
# - add ejecuta una suma de dos valores almacenados en registros y almacena el resultado en un registro
# - lw carga una palabra de una direccion de memoria a un registro
# - sw guarda el valor almacenado en un registro en una palabra de una direccion de memoria 


# Observa el programa e identifica qué es lo que hace. Descríbelo en una frase.
# - suma los valores de array1 y array2 y el resultado los almacena en el array 1


# ¿Qué papel tiene cada registro ($t0. . . $t4)?
# - $t0: almacenar la direccion de memoria del array1
# - $t1: almacenar la direccion de memoria del contador
# - $t2: almacenar la direccion de memoria del array2
# - $t3: almacena temporalmente los valores de array1 y el resultado de la suma
# - $t4: almacena temporalmente los valores de array2


# ¿Qué valores quedarán almacenados en array1 al terminar? ¿Y en array2?
# - en array1 la suma de los valores de ambos arrays, en array2 quedan los mismo valores iniciales

# ¿Cuántas instrucciones se ejecutan en una iteración del bucle? ¿Y fuera de él? ¿Cuántas ejecutaría el programa si los vectores tuviesen n elementos?
# bucle: 8 instrucciones
# fuera bucle: 9 instrucciones
# n elementos: 8*n + 9
