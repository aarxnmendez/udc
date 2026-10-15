/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * GROUP: 2.1
 * DATE: 13 / 03 / 2026
 */

#ifndef STATIC_LIST_H
#define STATIC_LIST_H

#include "types.h"
#include <stdbool.h>

#define MAX 25          /* Tamaño maximo de la lista estatica */
#define LNULL (-1)      /* Constante usada para indicar posiciones nulas */

typedef int tPosL;      /* Posicion de un elemento de la lista */

/* Representa una lista de proyectos implementada de forma estatica con arrays */
typedef struct tList {
    tPosL lastPos;      /* Posición del ultimo elemento de la lista */
    tItemL data[MAX];   /* Array de elementos de la lista */
} tList;

tList createEmptyList (tList* L);
/*
 * Objetivo: Crea una lista vacia.
 * Entrada: L: puntero a la lista a inicializar.
 * Salida: La lista inicializada.
 * Precondición: Ninguna.
 * Postcondición: La lista queda inicializada y no contiene elementos.
 */

bool isEmptyList (tList L);
/*
 * Objetivo: Determina si la lista está vacía.
 * Entrada: L: la lista a comprobar.
 * Salida: true si la lista está vacía, false en caso contrario.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 */

tPosL first (tList L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista.
 * Entrada: L: la lista.
 * Salida: La posición del primer elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 */

tPosL last (tList L);
/*
 * Objetivo: Devuelve la posición del último elemento de la lista.
 * Entrada: L: la lista.
 * Salida: La posición del último elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 */

tPosL next (tPosL pos, tList L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento siguiente al de la posición indicada.
 * Entrada: pos: la posición actual.
 *          L: la lista.
 * Salida: La posición del siguiente elemento o LNULL si no tiene siguiente.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 */

tPosL previous (tPosL pos, tList L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento anterior al de la posición indicada.
 * Entrada: pos: la posición actual.
 *          L: la lista.
 * Salida: La posición del elemento anterior o LNULL si no tiene anterior.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 */

bool insertItem (tItemL item, tPosL pos, tList* L);
/*
 * Objetivo: Inserta un elemento en la lista antes de la posición indicada.
 *           Si la posición es LNULL, entonces se añade al final.
 * Entrada: item: el elemento a insertar.
 *          pos: la posición antes de la cual se insertará el elemento (o LNULL para insertar al final).
 *          L: puntero a la lista.
 * Salida: true si el elemento fue insertado, false en caso contrario.
 * Precondición: La posición indicada es una posición válida en la lista o bien nula (LNULL).
 * Postcondición: Las posiciones de los elementos de la lista posteriores a la del elemento insertado pueden haber variado.
 */

tList deleteAtPosition (tPosL pos, tList* L);
/*
 * Objetivo: Elimina de la lista el elemento que ocupa la posición indicada.
 * Entrada: pos: la posición del elemento a eliminar.
 *          L: puntero a la lista.
 * Salida: La lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Las posiciones de los elementos de la lista posteriores a la de la posición eliminada pueden haber variado.
 */

tItemL getItem (tPosL pos, tList L);
/*
 * Objetivo: Devuelve el contenido del elemento de la lista que ocupa la posición indicada.
 * Entrada: pos: la posición del elemento a consultar.
 *          L: la lista.
 * Salida: El elemento en la posición indicada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 */

tList updateItem (tItemL item, tPosL pos, tList* L);
/*
 * Objetivo: Modifica el contenido del elemento situado en la posición indicada.
 * Entrada: item: el nuevo contenido para el elemento.
 *          pos: la posición del elemento a modificar.
 *          L: puntero a la lista.
 * Salida: La lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: El orden de los elementos de la lista no se ve modificado.
 */

tPosL findItem (tProjectName name, tList L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista cuyo nombre de proyecto
 *           se corresponda con el indicado.
 * Entrada: name: el nombre del proyecto a buscar.
 *          L: la lista.
 * Salida: La posición del elemento encontrado o LNULL si no existe tal elemento.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 */

#endif
