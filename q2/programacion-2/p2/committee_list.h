/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * GROUP: 2.1
 * DATE: 01 / 05 / 2026
 */

#ifndef PRO2_2026_COMMITTEE_LIST_H
#define PRO2_2026_COMMITTEE_LIST_H

#include "types.h"
#include "project_list.h"

#define MAXC 10
#define NULLC (-1)

typedef int tPosC;

typedef struct tItemC {
	tCommitteeName committeeName;
	tNumVotes totalEvaluators;
	tNumVotes validVotes;
	tNumVotes nullVotes;
	tListP projectList;
} tItemC;

typedef struct tListC {
	tPosC lastPos;
	tItemC data[MAXC];
} tListC;

tListC createEmptyListC (tListC* L);
/*
 * Objetivo: Crea una lista vacia.
 * Entrada: tListC: puntero a la lista a inicializar.
 * Salida: tListC: lista inicializada.
 * Precondición: Ninguna.
 * Postcondición: La lista queda inicializada y no contiene elementos.
 * Categoria: Constructora generadora.
 * Cabecera: createEmptyListC (tListC) -> tListC
 */

bool isEmptyListC (tListC L);
/*
 * Objetivo: Determina si la lista está vacía.
 * Entrada: tListC: lista a comprobar.
 * Salida: bool: true si la lista está vacía, false en caso contrario.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: isEmptyListC (tListC) -> bool
 */

tPosC firstC (tListC L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista.
 * Entrada: tListC: lista.
 * Salida: tPosC: posición del primer elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: firstC (tListC) -> tPosC
 */

tPosC lastC (tListC L);
/*
 * Objetivo: Devuelve la posición del último elemento de la lista.
 * Entrada: tListC: lista.
 * Salida: tPosC: posición del último elemento.
 * Precondición: La lista no está vacía.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: lastC (tListC) -> tPosC
 */

tPosC nextC (tPosC pos, tListC L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento siguiente al de la posición indicada.
 * Entrada: tPosC: posición actual.
 *          tListC: lista.
 * Salida: tPosC: posición del siguiente elemento o NULLC si no tiene siguiente.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: nextC (tPosC, tListC) -> tPosC
 */

tPosC previousC (tPosC pos, tListC L);
/*
 * Objetivo: Devuelve la posición en la lista del elemento anterior al de la posición indicada.
 * Entrada: tPosC: posición actual.
 *          tListC: lista.
 * Salida: tPosC: posición del elemento anterior o NULLC si no tiene anterior.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: previousC (tPosC, tListC) -> tPosC
 */

bool insertItemC (tItemC item, tListC* L);
/*
 * Objetivo: Inserta un elemento de forma ordenada en función del campo committeeName.
 * Entrada: tItemC: elemento a insertar.
 *          tListC: puntero a la lista.
 * Salida: bool: true si el elemento fue insertado, false en caso contrario.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Las posiciones de los elementos de la lista posteriores al insertado pueden cambiar de valor.
 * Categoria: Constructora generadora.
 * Cabecera: insertItemC (tItemC, tListC) -> bool
 */

tListC deleteAtPositionC (tPosC pos, tListC* L);
/*
 * Objetivo: Elimina de la lista el elemento que ocupa la posición indicada.
 * Entrada: tPosC: posición del elemento a eliminar.
 *          tListC: puntero a la lista.
 * Salida: tListC: lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista y el comité en esa posición tiene su projectList vacía.
 * Postcondición: Las posiciones de los elementos de la lista posteriores a la de la posición eliminada pueden haber variado.
 * Categoria: Destructora.
 * Cabecera: deleteAtPositionC (tPosC, tListC) -> tListC
 */

tItemC getItemC (tPosC pos, tListC L);
/*
 * Objetivo: Devuelve el contenido del elemento de la lista que ocupa la posición indicada.
 * Entrada: tPosC: posición del elemento a consultar.
 *          tListC: lista.
 * Salida: tItemC: elemento en la posición indicada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: getItemC (tPosC, tListC) -> tItemC
 */

tListC updateItemC (tItemC item, tPosC pos, tListC* L);
/*
 * Objetivo: Modifica el contenido del elemento situado en la posición indicada.
 * Entrada: tItemC: nuevo contenido para el elemento.
 *          tPosC: posición del elemento a modificar.
 *          tListC: puntero a la lista.
 * Salida: tListC: lista modificada.
 * Precondición: La posición indicada es una posición válida en la lista.
 * Postcondición: El orden de los elementos de la lista no se ve modificado.
 * Categoria: Constructora modificadora.
 * Cabecera: updateItemC (tItemC, tPosC, tListC) -> tListC
 */

tPosC findItemC (tCommitteeName name, tListC L);
/*
 * Objetivo: Devuelve la posición del primer elemento de la lista cuyo nombre de comité
 *           se corresponda con el indicado.
 * Entrada: tCommitteeName: nombre del comité a buscar.
 *          tListC: lista.
 * Salida: tPosC: posición del elemento encontrado o NULLC si no existe tal elemento.
 * Precondición: La lista debe estar previamente inicializada.
 * Postcondición: Ninguna.
 * Categoria: Observadora.
 * Cabecera: findItemC (tCommitteeName, tListC) -> tPosC
 */

#endif
