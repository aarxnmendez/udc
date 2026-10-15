/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * GROUP: 2.1
 * DATE: 01 / 05 / 2026
*/

#include "project_list.h"
#include <stdlib.h>
#include <string.h>

bool createNode (tPosP* pos) {
    *pos = malloc(sizeof(tNode));  /* Reserva memoria para un nodo */
    return *pos != NULLP;  /* Devuelve true si se reservó correctamente */
}

tListP createEmptyListP (tListP* L) {
    *L = NULLP;  /* Inicializa la lista a NULLP (lista vacia) */
    return *L;
}

bool isEmptyListP (tListP L) {
    return L == NULLP;
}

tPosP firstP (tListP L) {
    return L;
}

tPosP lastP (tListP L) {
    tPosP pos;

    /* Recorrer la lista hasta el ultimo nodo */
    for (pos = L; pos->next != NULLP; pos = pos->next);

    return pos;
}

tPosP nextP (tPosP pos, tListP L) {
    return pos->next;
}

tPosP previousP (tPosP pos, tListP L) {
    tPosP q;

    if (pos == L) {  /* Primera posicion de la lista */
        return NULLP;
    } else {
        /* Recorrer la lista hasta encontrar el nodo anterior */
        for (q = L; q->next != pos; q = q->next);
        return q;
    }
}

bool insertItemP (tItemP item, tListP* L) {
    tPosP p;
    tPosP q;
    tPosP r;

    if (!createNode(&q)) {  /* No se pudo reservar memoria */
        return false;
    }

    q->data = item;
    q->next = NULLP;

    if (*L == NULLP) {  /* Lista vacia */
        *L = q;
        return true;
    }

    p = NULLP;
    r = *L;

    /* Buscar la primera posicion donde el nuevo nombre no sea mayor */
    while ((r != NULLP) && (strcmp(r->data.projectName, item.projectName) < 0)) {
        p = r;
        r = r->next;
    }

    /* Si ya existe ese projectName no se inserta */
    if ((r != NULLP) && (strcmp(r->data.projectName, item.projectName) == 0)) {
        free(q);
        return false;
    }

    /* Insertar al principio o entre p y r */
    if (p == NULLP) {
        q->next = *L;
        *L = q;
    } else {
        p->next = q;
        q->next = r;
    }

    return true;
}

tListP deleteAtPositionP (tPosP pos, tListP* L) {
    tPosP q;

    if (pos == *L) {  /* Eliminar nodo inicial */
        *L = (*L)->next;
    } else if (pos->next == NULLP) {  /* Eliminar nodo final */
        for (q = *L; q->next != pos; q = q->next);
        q->next = NULLP;
    } else {  /* Eliminar nodo intermedio */
        q = pos->next;
        pos->data = q->data;
        pos->next = q->next;
        pos = q;  /* Para que free(pos) elimine el nodo correcto */
    }

    free(pos);  /* Liberar memoria del nodo */
    return *L;
}

tItemP getItemP (tPosP pos, tListP L) {
    return pos->data;
}

tListP updateItemP (tItemP item, tPosP pos, tListP* L) {
    pos->data = item;
    return *L;
}

tPosP findItemP (tProjectName name, tListP L) {
    tPosP pos;

    /* Como la lista esta ordenada, paramos al sobrepasar el nombre buscado */
    for (pos = L; (pos != NULLP) && (strcmp(pos->data.projectName, name) < 0); pos = pos->next);

    if ((pos != NULLP) && (strcmp(pos->data.projectName, name) == 0)) {
        return pos;
    }

    return NULLP;
}
