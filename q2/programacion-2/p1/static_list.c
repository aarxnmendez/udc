/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * GROUP: 2.1
 * DATE: 13 / 03 / 2026
 */

#include "static_list.h"

#include <string.h>

tList createEmptyList (tList* L) {
    L->lastPos = LNULL;  /* Inicializa la ultima posicion a LNULL (lista vacia) */
    return *L;
}

bool isEmptyList (tList L) {
    return L.lastPos == LNULL;
}

tPosL first (tList L) {
    return 0;
}

tPosL last (tList L) {
    return L.lastPos;
}

tPosL next (tPosL pos, tList L) {
    return (pos == L.lastPos) ? LNULL : pos + 1;
}

tPosL previous (tPosL pos, tList L) {
    return (pos == 0) ? LNULL : pos - 1;
}

bool insertItem (tItemL item, tPosL pos, tList* L) {
    if (L->lastPos == MAX - 1) return false;  /* La lista esta llena */

    if (pos == LNULL) {  /* Insercion al final */
        L->lastPos++;
        L->data[L->lastPos] = item;
        return true;
    }

    /* Desplazar elementos hacia la derecha para hacer espacio */
    for (tPosL i = L->lastPos; i >= pos; i--) {
        L->data[i + 1] = L->data[i];
    }

    L->data[pos] = item;  /* Insertar el elemento en la posicion indicada */
    L->lastPos++;

    return true;
}

tList deleteAtPosition (tPosL pos, tList* L) {
    /* Desplazar elementos hacia la izquierda para cubrir el hueco */
    for (tPosL i = pos; i < L->lastPos; i++) {
        L->data[i] = L->data[i+1];
    }

    L->lastPos--;

    return *L;
}

tItemL getItem (tPosL pos, tList L) {
    return L.data[pos];
}

tList updateItem (tItemL item, tPosL pos, tList* L) {
    L->data[pos] = item;
    return *L;
}

tPosL findItem (tProjectName name, tList L) {
    tPosL posItem = LNULL;  /* Posicion del elemento encontrado */

    if (L.lastPos == LNULL) {
        return LNULL;
    }

    /* Recorrer la lista buscando el proyecto por nombre */
    for (tPosL i = 0; i <= L.lastPos; i++) {
        if (strcmp(L.data[i].projectName, name) == 0) {
            posItem = i;
            break;  /* Salir del bucle al encontrar el primer elemento */
        }
    }

    return posItem;
}



