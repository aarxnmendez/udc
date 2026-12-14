/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * GROUP: 2.1
 * DATE: 01 / 05 / 2026
*/

#ifndef PRO2_2026_PROJECT_LIST_H
#define PRO2_2026_PROJECT_LIST_H

#include "types.h"
#include <stdbool.h>

#define NULLP NULL  /* Constante utilizada para representar posiciones nulas en la lista de proyectos */

typedef struct tItemP {  /* Datos de un elemento de la lista (un proyecto) */
    tProjectName projectName;
    tNumVotes numVotes;
    tProjectEco projectEco;
} tItemP;

typedef struct tNode* tPosP;  /* Posición de un elemento en la lista de proyectos (puntero a nodo) */

typedef struct tNode {
    tItemP data;  /* Datos del proyecto */
    tPosP next;   /* Puntero al siguiente nodo */
} tNode;

typedef tPosP tListP;


/* Operaciones incluidas en el TAD ProjectList */
tListP createEmptyListP (tListP* L);
/*
 * Objetivo: Crea una lista vacia.
 * Entrada: tListP: puntero a la lista a inicializar.
 * Salida: tListP: lista inicializada.
 * Precondición: Ninguna.
 * Postcondición: La lista queda inicializada y no contiene elementos.
 * Categoria: Constructora generadora.
 * Cabecera: createEmptyListP (tListP) -> tListP
 */

bool isEmptyListP (tListP L);
/*
 * Objetivo: Determina si la lista está vacía.
 * Entrada: tListP: lista a comprobar.
 * Salida: bool: true si la lista está vacía, false en caso contrario.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: isEmptyListP (tListP) -> bool
 */

tPosP firstP (tListP L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista.
 * Entrada: tListP: lista.
 * Salida: tPosP: posición del primer elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: firstP (tListP) -> tPosP
 */

tPosP lastP (tListP L);
/*
 * Objetivo: Devuelve la posición del último elemento de la lista.
 * Entrada: tListP: lista.
 * Salida: tPosP: posición del último elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: lastP (tListP) -> tPosP
 */

tPosP nextP (tPosP pos, tListP L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento siguiente al de la posición indicada.
 * Entrada: tPosP: posición actual.
 *          tListP: lista.
 * Salida: tPosP: posición del siguiente elemento o NULLP si no tiene siguiente.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: nextP (tPosP, tListP) -> tPosP
 */

tPosP previousP (tPosP pos, tListP L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento anterior al de la posición indicada.
 * Entrada: tPosP: posición actual.
 *          tListP: lista.
 * Salida: tPosP: posición del elemento anterior o NULLP si no tiene anterior.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: previousP (tPosP, tListP) -> tPosP
 */

bool insertItemP (tItemP item, tListP* L);
/*
 * Objetivo: Inserta un elemento de forma ordenada en función del campo projectName.
 * Entrada: tItemP: elemento a insertar.
 *          tListP: puntero a la lista.
 * Salida: bool: true si el elemento fue insertado, false en caso contrario.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Las posiciones de los elementos de la lista posteriores a la del elemento insertado pueden haber variado.
 * Categoria: Constructora generadora.
 * Cabecera: insertItemP (tItemP, tListP) -> bool
 */

tListP deleteAtPositionP (tPosP pos, tListP* L);
/*
 * Objetivo: Elimina de la lista el elemento que ocupa la posición indicada.
 * Entrada: tPosP: posición del elemento a eliminar.
 *          tListP: puntero a la lista.
 * Salida: tListP: lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Las posiciones de los elementos de la lista posteriores a la de la posición eliminada pueden haber variado.
 * Categoria: Destructora.
 * Cabecera: deleteAtPositionP (tPosP, tListP) -> tListP
 */

tItemP getItemP (tPosP pos, tListP L);
/*
 * Objetivo: Devuelve el contenido del elemento de la lista que ocupa la posición indicada.
 * Entrada: tPosP: posición del elemento a consultar.
 *          tListP: lista.
 * Salida: tItemP: elemento en la posición indicada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: getItemP (tPosP, tListP) -> tItemP
 */

tListP updateItemP (tItemP item, tPosP pos, tListP* L);
/*
 * Objetivo: Modifica el contenido del elemento situado en la posición indicada.
 * Entrada: tItemP: nuevo contenido para el elemento.
 *          tPosP: posición del elemento a modificar.
 *          tListP: puntero a la lista.
 * Salida: tListP: lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: El orden de los elementos de la lista no se ve modificado.
 * Categoria: Constructora modificadora.
 * Cabecera: updateItemP (tItemP, tPosP, tListP) -> tListP
 */

tPosP findItemP (tProjectName name, tListP L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista cuyo nombre de proyecto
 *           se corresponda con el indicado.
 * Entrada: tProjectName: nombre del proyecto a buscar.
 *          tListP: lista.
 * Salida: tPosP: posición del elemento encontrado o NULLP si no existe tal elemento.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: findItemP (tProjectName, tListP) -> tPosP
 */

#endif