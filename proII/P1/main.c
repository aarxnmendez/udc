/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * GROUP: 2.1
 * DATE: 13 / 03 / 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

#define MAX_BUFFER 255

#ifdef DYNAMIC_LIST
#include "dynamic_list.h"
#endif
#ifdef STATIC_LIST
#include "static_list.h"
#endif

/* Procesa el alta de un proyecto nuevo en la lista. */
void New(char *commandNumber, char command, char *projectName, char *ecoStr, tList *projectList) {
    tItemL project;
    tPosL pos;

    /* Imprimir cabecera */
    printf("********************\n");
    printf("%s %c: project %s category %s\n", commandNumber, command, projectName, ecoStr);

    /* Revisar si ya existe un proyecto con ese nombre */
    pos = findItem(projectName, *projectList);
    if (pos != LNULL) {
        printf("+ Error: New not possible\n");
        return;
    }

    /* Inicializar el proyecto */
    strcpy(project.projectName, projectName);
    project.numVotes = 0;

    /* Inicializar la categoria del proyecto (eco = true, non-eco=false)*/
    if (strcmp(ecoStr, "eco") == 0) {
        project.projectEco = true;
    } else {
        project.projectEco = false;
    }

    /* Insertar el proyecto en la lista, si no es posible, imprimir error */
    if (!insertItem(project, LNULL, projectList)) {
        printf("+ Error: New not possible\n");
        return;
    }

    /* Imprimir confirmacion */
    printf("* New: project %s category %s\n", projectName, ecoStr);
}

/* Muestra las estadisticas actuales de proyectos, votos nulos y participacion. */
void Stats(char *commandNumber, char command, char *totalEvaluatorsStr, tList *projectList, int *nullVotes) {
    tPosL pos;
    tItemL project;
    int totalEvaluators = atoi(totalEvaluatorsStr);
    int totalValidVotes = 0;
    int totalVotes = 0;
    float percentage;
    
    /* Imprimir cabecera */
    printf("********************\n");
    printf("%s %c: totalevaluators %s\n", commandNumber, command, totalEvaluatorsStr);
    
    /* Comprobar si la lista esta vacia */
    if (isEmptyList(*projectList)) {
        printf("+ Error: Stats not possible\n");
        return;
    }
    
    /* Calcular total de votos validos */
    for (pos = first(*projectList); pos != LNULL; pos = next(pos, *projectList)) {
        project = getItem(pos, *projectList);
        totalValidVotes += project.numVotes;
    }
    
    /* Mostrar cada proyecto con su porcentaje */
    for (pos = first(*projectList); pos != LNULL; pos = next(pos, *projectList)) {
        project = getItem(pos, *projectList);
        
        if (totalValidVotes > 0) {
            percentage = (float)project.numVotes / totalValidVotes * 100.0;
        } else {
            percentage = 0.0;
        }
        
        printf("Project %s category %s numvotes %d (%.2f%%)\n", 
               project.projectName,
               project.projectEco ? "eco" : "non-eco",
               project.numVotes,
               percentage);
    }
    
    /* Mostrar votos nulos */
    printf("Null votes %d\n", *nullVotes);
    
    /* Calcular y mostrar participacion */
    totalVotes = totalValidVotes + *nullVotes;
    
    if (totalEvaluators > 0) {
        percentage = (float)totalVotes / totalEvaluators * 100.0;
    } else {
        percentage = 0.0;
    }
    
    printf("Participation: %d votes from %d evaluators (%.2f%%)\n", 
           totalVotes, totalEvaluators, percentage);
}

/* Procesa un voto para el proyecto indicado o lo contabiliza como nulo si no existe. */
void Vote(char *commandNumber, char command, char *projectName, tList *projectList, int *nullVotes) {
    tPosL pos;
    tItemL project;

    /* Imprimir cabecera */
    printf("********************\n");
    printf("%s %c: project %s\n", commandNumber, command, projectName);

    /* Buscar el proyecto */
    pos = findItem(projectName, *projectList);

    if (pos == LNULL) {
        /* Proyecto no encontrado - voto nulo */
        printf("+ Error: Vote not possible. Project %s not found. NULLVOTE\n", projectName);
        (*nullVotes)++;
        return;
    }

    /* Incrementar votos del proyecto */
    project = getItem(pos, *projectList);
    project.numVotes++;
    updateItem(project, pos, projectList);

    /* Imprimir confirmacion */
    printf("* Vote: project %s category %s numvotes %d\n",
           project.projectName,
           project.projectEco ? "eco" : "non-eco",
           project.numVotes);
}

/* Descalifica un proyecto, elimina su entrada y suma sus votos a los votos nulos. */
void Disqualify(char *commandNumber, char command, char *projectName, tList *projectList, int *nullVotes) {
    tPosL pos;
    tItemL project;
    
    /* Imprimir cabecera */
    printf("********************\n");
    printf("%s %c: project %s\n", commandNumber, command, projectName);
    
    /* Buscar el proyecto */
    pos = findItem(projectName, *projectList);
    
    if (pos == LNULL || isEmptyList(*projectList)) {
        printf("+ Error: Disqualify not possible\n");
        return;
    }
    
    /* Obtener datos antes de eliminar */
    project = getItem(pos, *projectList);
    
    /* Imprimir confirmacion */
    printf("* Disqualify: project %s category %s\n", 
           project.projectName, 
           project.projectEco ? "eco" : "non-eco");
    
    /* Pasar votos a nulos */
    *nullVotes += project.numVotes;
    
    /* Eliminar el proyecto */
    deleteAtPosition(pos, projectList);
}

void processCommand(char *commandNumber, char command, char *param1, char *param2, tList *projectList, int *nullVotes) {
    switch (command) {
        case 'N':
            New(commandNumber, command, param1, param2, projectList);
            break;
        case 'V':
            Vote(commandNumber, command, param1, projectList, nullVotes);
            break;
        case 'D':
            Disqualify(commandNumber, command, param1, projectList, nullVotes);
            break;
        case 'S':
            Stats(commandNumber, command, param1, projectList, nullVotes);
            break;
        default:
            break;
    }
}

void readTasks(char *filename, tList *projectList, int *nullVotes) {
    FILE *f = NULL;
    char *commandNumber, *command, *param1, *param2;
    const char delimiters[] = " \n\r";
    char buffer[MAX_BUFFER];

    f = fopen(filename, "r");

    if (f != NULL) {

        while (fgets(buffer, MAX_BUFFER, f)) {
            commandNumber = strtok(buffer, delimiters);
            command = strtok(NULL, delimiters);
            param1 = strtok(NULL, delimiters);
            param2 = strtok(NULL, delimiters);

            processCommand(commandNumber, command[0], param1, param2, projectList, nullVotes);
        }

        fclose(f);

    } else {
        printf("Cannot open file %s.\n", filename);
    }
}

/* Inicializa la lista y lanza el procesamiento del fichero de entrada seleccionado. */
int main(int nargs, char **args) {
    tList projectList; /* Lista de proyectos */
    int nullVotes = 0; /* Contador de votos nulos */
    char *file_name = "new.txt";

    if (nargs > 1) {
        file_name = args[1];
    } else {
        #ifdef INPUT_FILE
        file_name = INPUT_FILE;
        #endif
    }

    createEmptyList(&projectList); /* Inicializar lista de proyectos */
    readTasks(file_name, &projectList, &nullVotes); /* Leer tareas desde el archivo */

    return 0;
}






