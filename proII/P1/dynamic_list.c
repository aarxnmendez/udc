/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * GROUP: 2.1
 * DATE: 13 / 03 / 2026
 */

#include "dynamic_list.h"

#include <stdlib.h>
#include <string.h>

/* Reserva memoria para un nuevo nodo de la lista dinamica. */
bool createNode (tPosL* pos) {
    *pos = malloc(sizeof(tNode));  /* Reserva memoria para un nodo */
    return *pos != LNULL;  /* Devuelve true si se reservó correctamente */
}

tList createEmptyList (tList* L) {
    *L = LNULL;  /* Inicializa la lista a LNULL (lista vacia) */
    return *L;
}

bool isEmptyList (tList L) {
    return L == LNULL;
}

tPosL first (tList L) {
    return L;
}

tPosL last (tList L) {
    tPosL pos;

    /* Recorrer la lista hasta el ultimo nodo */
    for (pos = L; pos->next != LNULL; pos = pos->next);

    return pos;
}

tPosL next (tPosL pos, tList L) {
    return pos->next;
}

tPosL previous (tPosL pos, tList L) {
    tPosL q;

    if (pos == L) {  /* Primera posicion de la lista */
        return LNULL;
    } else {
        /* Recorrer la lista hasta encontrar el nodo anterior */
        for (q = L; q->next != pos; q = q->next);
        return q;
    }
}

bool insertItem (tItemL item, tPosL pos, tList *L) {
    tPosL q, r;

    if (!createNode(&q)) {  /* Fallo al crear el nodo */
        return false;
    } else {
        q->data = item;
        q->next = LNULL;

        if (*L == LNULL) {  /* Lista vacia */
            *L = q;
        } else if (pos == LNULL) {  /* Insertar al final de la lista */
            for (r = *L; r->next != LNULL; r = r->next);
            r->next = q;
        } else if (*L == pos) {  /* Insertar al principio de la lista */
            q->next = pos;
            *L = q;
        } else {  /* Insertar en una posicion valida de la lista */
            q->data = pos->data;
            pos->data = item;
            q->next = pos->next;
            pos->next = q;
        }

        return true;
    }
}

tList deleteAtPosition (tPosL pos, tList* L) {
    tPosL q;

    if (pos == *L) {  /* Eliminar nodo inicial */
        *L = (*L)->next;
    } else if (pos->next == LNULL) {  /* Eliminar nodo final */
        for (q = *L; q->next != pos; q = q->next);
        q->next = LNULL;
    } else {  /* Eliminar nodo intermedio */
        q = pos->next;
        pos->data = q->data;
        pos->next = q->next;
        pos = q;  /* Para que free(pos) elimine el nodo correcto */
    }

    free(pos);  /* Liberar memoria del nodo */
    return *L;
}

tItemL getItem (tPosL pos, tList L) {
    return pos->data;
}

tList updateItem (tItemL item, tPosL pos, tList* L) {
    pos->data = item;
    return *L;
}

tPosL findItem (tProjectName name, tList L) {
    tPosL pos;

    /* Recorrer la lista buscando el proyecto por nombre */
    for (pos = L; (pos != LNULL) && (strcmp(pos->data.projectName, name) != 0); pos = pos->next);

    return pos;
}