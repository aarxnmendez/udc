/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * GROUP: 2.1
 * DATE: 01 / 05 / 2026
 */

#include "committee_list.h"
#include <string.h>

tListC createEmptyListC (tListC* L) {
	/* Inicializa la ultima posicion a NULLC (lista vacia) */
	L->lastPos = NULLC;
	return *L;
}

bool isEmptyListC (tListC L) {
	return L.lastPos == NULLC;
}

tPosC firstC (tListC L) {
	return 0;
}

tPosC lastC (tListC L) {
	return L.lastPos;
}

tPosC nextC (tPosC pos, tListC L) {
	return (pos == L.lastPos) ? NULLC : pos + 1;
}

tPosC previousC (tPosC pos, tListC L) {
	return (pos == 0) ? NULLC : pos - 1;
}

bool insertItemC (tItemC item, tListC* L) {
	tPosC p;
	tPosC q;

	/* La lista esta llena */
	if (L->lastPos == MAXC - 1) {
		return false;
	}

	/* Recorrer la lista buscando la posicion de insercion por nombre */
	p = 0;
	while ((p <= L->lastPos) && (strcmp(L->data[p].committeeName, item.committeeName) < 0)) {
		p++;
	}

	/* Si ya existe un comite con ese nombre no se inserta */
	if ((p <= L->lastPos) && (strcmp(L->data[p].committeeName, item.committeeName) == 0)) {
		return false;
	}

	/* Desplazar elementos hacia la derecha para hacer espacio */
	for (q = L->lastPos; q >= p; q--) {
		L->data[q + 1] = L->data[q];
	}

	/* Insertar el elemento en la posicion indicada */
	L->data[p] = item;
	L->lastPos++;
	return true;
}

tListC deleteAtPositionC (tPosC pos, tListC* L) {
	tPosC p;

	/* Desplazar elementos hacia la izquierda para cubrir el hueco */
	for (p = pos; p < L->lastPos; p++) {
		L->data[p] = L->data[p + 1];
	}

	L->lastPos--;
	return *L;
}

tItemC getItemC (tPosC pos, tListC L) {
	return L.data[pos];
}

tListC updateItemC (tItemC item, tPosC pos, tListC* L) {
	L->data[pos] = item;
	return *L;
}

tPosC findItemC (tCommitteeName name, tListC L) {
	tPosC p;

	/* Recorrer la lista buscando el comite por nombre */
	p = 0;
	while ((p <= L.lastPos) && (strcmp(L.data[p].committeeName, name) < 0)) {
		p++;
	}

	if ((p <= L.lastPos) && (strcmp(L.data[p].committeeName, name) == 0)) {
		return p;
	}

	return NULLC;
}
