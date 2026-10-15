/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * GROUP: 2.1
 * DATE: 01 / 05 / 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "committee_list.h"

#define MAX_BUFFER 255

/*
 * Objetivo: Dar de alta un comite evaluador con su numero total de evaluadores.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tCommitteeName: nombre del comite.
 *   tNumVotes: numero total de evaluadores.
 *   tListC: lista de comites a modificar.
 * Salidas:
 *   tListC: lista de comites actualizada si la insercion es correcta.
 *           El nuevo comite incluye su tListP inicializada vacia.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   Si no hay error, el nuevo comite queda insertado manteniendo el orden.
 * Categoria: Constructora modificadora.
 * Cabecera: Create (char, char, tCommitteeName, tNumVotes, tListC) -> tListC
 */
void Create(char *commandNumber, char command, tCommitteeName committeeName, tNumVotes totalEvaluators, tListC *committeeList) {
    tItemC committee;
    tPosC pos;

    printf("********************\n");
    printf("%s %c: committee %s totalevaluators %d\n", commandNumber, command, committeeName, totalEvaluators);

    pos = findItemC(committeeName, *committeeList);

    if (pos != NULLC) {
        printf("+ Error: Create not possible\n");
    } else {
        strcpy(committee.committeeName, committeeName);
        committee.totalEvaluators = totalEvaluators;
        committee.validVotes = 0;
        committee.nullVotes = 0;
        createEmptyListP(&committee.projectList);

        if (!insertItemC(committee, committeeList)) {
            printf("+ Error: Create not possible\n");
        } else {
            printf("* Create: committee %s totalevaluators %d\n", committeeName, committee.totalEvaluators);
        }
    }
}

/*
 * Objetivo: Dar de alta un proyecto en el comite indicado, con 0 votos.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tCommitteeName: nombre del comite destino.
 *   tProjectName: nombre del proyecto a insertar.
 *   tProjectEco: categoria ecologica del proyecto.
 *   tListC: lista de comites a modificar.
 * Salidas:
 *   tListC: lista de comites actualizada si la insercion es correcta.
 *           Puede cambiar la tListP del comite destino.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   Si no hay error, el proyecto queda insertado en orden en la tListP local del comite.
 * Categoria: Constructora modificadora.
 * Cabecera: New (char, char, tCommitteeName, tProjectName, tProjectEco, tListC) -> tListC
 */
void New(char *commandNumber, char command, tCommitteeName committeeName, tProjectName projectName, tProjectEco projectEco, tListC *committeeList) {
    tPosC pos;
    tItemC committee;
    tItemP project;
    const char *ecoText;

    ecoText = projectEco ? "eco" : "non-eco";

    printf("********************\n");
    printf("%s %c: committee %s project %s category %s\n", commandNumber, command, committeeName, projectName, ecoText);

    pos = findItemC(committeeName, *committeeList);

    if (pos == NULLC) {
        printf("+ Error: New not possible\n");
    } else {
        committee = getItemC(pos, *committeeList);

        strcpy(project.projectName, projectName);
        project.numVotes = 0;
        project.projectEco = projectEco;

        if (!insertItemP(project, &committee.projectList)) {
            printf("+ Error: New not possible\n");
        } else {
            updateItemC(committee, pos, committeeList);
            printf("* New: committee %s project %s category %s\n", committeeName, projectName, ecoText);
        }
    }
}

/*
 * Objetivo: Mostrar estadisticas de votos y participacion de todos los comites.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tListC: lista de comites a consultar.
 * Salidas:
 *   No devuelve valores; muestra la informacion por pantalla.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   No modifica la lista de comites.
 * Categoria: Observadora.
 * Cabecera: Stats (char, char, tListC) -> void
 */
void Stats(char *commandNumber, char command, tListC *committeeList) {
    tPosC posC;
    tPosP posP;
    tItemC committee;
    tItemP project;
    int totalVotes;
    float percentage;

    printf("********************\n");
    printf("%s %c:\n", commandNumber, command);

    if (isEmptyListC(*committeeList)) {
        printf("+ Error: Stats not possible\n");
    } else {
        for (posC = firstC(*committeeList); posC != NULLC; posC = nextC(posC, *committeeList)) {
            committee = getItemC(posC, *committeeList);

            printf("Committee %s\n", committee.committeeName);

            if (isEmptyListP(committee.projectList)) {
                printf("No projects\n");
            } else {
                for (posP = firstP(committee.projectList); posP != NULLP; posP = nextP(posP, committee.projectList)) {
                    project = getItemP(posP, committee.projectList);

                    if (committee.validVotes > 0) {
                        percentage = (float) project.numVotes / committee.validVotes * 100.0;
                    } else {
                        percentage = 0.0;
                    }

                    printf("Project %s category %s numvotes %d (%.2f%%)\n",
                           project.projectName,
                           project.projectEco ? "eco" : "non-eco",
                           project.numVotes,
                           percentage);
                }
            }

            totalVotes = committee.validVotes + committee.nullVotes;
            printf("Nullvotes %d\n", committee.nullVotes);

            if (committee.totalEvaluators > 0) {
                percentage = (float) totalVotes / committee.totalEvaluators * 100.0;
            } else {
                percentage = 0.0;
            }

            printf("Participation: %d votes from %d evaluators (%.2f%%)\n",
                   totalVotes,
                   committee.totalEvaluators,
                   percentage);

            printf("\n");
        }
    }
}

/*
 * Objetivo: Registrar un voto para un proyecto de un comite.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tCommitteeName: nombre del comite.
 *   tProjectName: nombre del proyecto.
 *   tListC: lista de comites a modificar.
 * Salidas:
 *   tListC: lista de comites actualizada con el voto valido o nulo.
 *           Puede cambiar la tListP local del comite y sus contadores de votos.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   Si el proyecto existe, aumenta validVotes del comite y numVotes del proyecto
 *   dentro de la tListP local.
 *   Si no existe, aumenta nullVotes del comite.
 * Categoria: Constructora modificadora.
 * Cabecera: Vote (char, char, tCommitteeName, tProjectName, tListC) -> tListC
 */
void Vote(char *commandNumber, char command, tCommitteeName committeeName, tProjectName projectName, tListC *committeeList) {
    tPosC posC;
    tPosP posP;
    tItemC committee;
    tItemP project;

    printf("********************\n");
    printf("%s %c: committee %s project %s\n", commandNumber, command, committeeName, projectName);

    posC = findItemC(committeeName, *committeeList);

    if (posC == NULLC) {
        printf("+ Error: Vote not possible\n");
    } else {
        committee = getItemC(posC, *committeeList);
        posP = findItemP(projectName, committee.projectList);

        if (posP == NULLP) {
            printf("+ Error: Vote not possible. Project %s not found in committee %s. NULLVOTE\n", projectName, committeeName);
            committee.nullVotes++;
            updateItemC(committee, posC, committeeList);
        } else {
            project = getItemP(posP, committee.projectList);
            project.numVotes++;
            committee.validVotes++;
            updateItemP(project, posP, &committee.projectList);
            updateItemC(committee, posC, committeeList);

            printf("* Vote: committee %s project %s category %s numvotes %d\n",
                   committeeName,
                   projectName,
                   project.projectEco ? "eco" : "non-eco",
                   project.numVotes);
        }
    }
}

/*
 * Objetivo: Descalificar un proyecto en todos los comites, eliminandolo de cada lista local.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tProjectName: nombre del proyecto a descalificar.
 *   tListC: lista de comites a modificar.
 * Salidas:
 *   tListC: lista actualizada tras eliminar el proyecto en cada comite.
 *           Ajusta validVotes y nullVotes cuando procede.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   En cada comite, si existia el proyecto, sus votos pasan de validos a nulos.
 * Categoria: Destructora.
 * Cabecera: Disqualify (char, char, tProjectName, tListC) -> tListC
 */
void Disqualify(char *commandNumber, char command, tProjectName projectName, tListC *committeeList) {
    tPosC posC;
    tPosP posP;
    tItemC committee;
    tItemP project;

    printf("********************\n");
    printf("%s %c: project %s\n", commandNumber, command, projectName);

    if (isEmptyListC(*committeeList)) {
        printf("+ Error: Disqualify not possible\n");
    } else {
        for (posC = firstC(*committeeList); posC != NULLC; posC = nextC(posC, *committeeList)) {
            committee = getItemC(posC, *committeeList);

            printf("Committee %s\n", committee.committeeName);

            posP = findItemP(projectName, committee.projectList);

            if (posP == NULLP) {
                printf("No project %s\n", projectName);
            } else {
                project = getItemP(posP, committee.projectList);
                committee.validVotes -= project.numVotes;
                committee.nullVotes += project.numVotes;
                deleteAtPositionP(posP, &committee.projectList);
                updateItemC(committee, posC, committeeList);
                printf("Project %s disqualified\n", projectName);
            }

            printf("\n");
        }
    }
}

/*
 * Objetivo: Eliminar comites sin votos validos.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tListC: lista de comites a modificar.
 * Salidas:
 *   tListC: lista de comites tras eliminar los que tengan 0 votos validos.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   Libera la memoria de la lista de proyectos de cada comite eliminado.
 * Categoria: Destructora.
 * Cabecera: Remove (char, char, tListC) -> tListC
 */
void Remove(char *commandNumber, char command, tListC *committeeList) {
    tPosC posC;
    tItemC committee;
    tPosP posP;
    bool removed;

    printf("********************\n");
    printf("%s %c:\n", commandNumber, command);

    if (isEmptyListC(*committeeList)) {
        printf("+ Error: Remove not possible\n");
    } else {
        removed = false;
        posC = firstC(*committeeList);

        while (posC != NULLC) {
            committee = getItemC(posC, *committeeList);

            if (committee.validVotes == 0) {
                while (!isEmptyListP(committee.projectList)) {
                    posP = firstP(committee.projectList);
                    deleteAtPositionP(posP, &committee.projectList);
                }
                updateItemC(committee, posC, committeeList);
                deleteAtPositionC(posC, committeeList);
                removed = true;
                printf("* Remove: committee %s\n", committee.committeeName);
                if (isEmptyListC(*committeeList)) {
                    posC = NULLC;
                } else if (posC > lastC(*committeeList)) {
                    posC = NULLC;
                }
            } else {
                posC = nextC(posC, *committeeList);
            }
        }

        if (!removed) {
            printf("+ Error: Remove not possible\n");
        }
    }
}

/*
 * Objetivo: Mostrar el proyecto ganador por categoria (eco y non-eco) en cada comite.
 * Entradas:
 *   char: numero de orden del comando.
 *   char: tipo de comando.
 *   tListC: lista de comites a consultar.
 * Salidas:
 *   No devuelve valores; muestra la informacion por pantalla.
 * Precondiciones:
 *   tListC esta inicializada.
 * Postcondiciones:
 *   No modifica la lista de comites.
 * Categoria: Observadora.
 * Cabecera: Winners (char, char, tListC) -> void
 */
void Winners(char *commandNumber, char command, tListC *committeeList) {
    tPosC posC;
    tPosP posP;
    tItemC committee;
    tItemP project;
    tItemP bestEco;
    tItemP bestNonEco;
    tItemP winner;
    bool hasEco;
    bool hasNonEco;
    bool empateEco;
    bool empateNonEco;

    printf("********************\n");
    printf("%s %c:\n", commandNumber, command);

    if (isEmptyListC(*committeeList)) {
        printf("+ Error: Winners not possible\n");
    } else {
        for (posC = firstC(*committeeList); posC != NULLC; posC = nextC(posC, *committeeList)) {
            committee = getItemC(posC, *committeeList);
            hasEco = false;
            hasNonEco = false;
            empateEco = false;
            empateNonEco = false;

            for (posP = firstP(committee.projectList); posP != NULLP; posP = nextP(posP, committee.projectList)) {
                project = getItemP(posP, committee.projectList);

                if (project.projectEco) {
                    if (!hasEco) {
                        bestEco = project;
                        hasEco = true;
                        empateEco = false;
                    } else if (project.numVotes > bestEco.numVotes) {
                        bestEco = project;
                        empateEco = false;
                    } else if (project.numVotes == bestEco.numVotes) {
                        empateEco = true;
                    }
                } else {
                    if (!hasNonEco) {
                        bestNonEco = project;
                        hasNonEco = true;
                        empateNonEco = false;
                    } else if (project.numVotes > bestNonEco.numVotes) {
                        bestNonEco = project;
                        empateNonEco = false;
                    } else if (project.numVotes == bestNonEco.numVotes) {
                        empateNonEco = true;
                    }
                }
            }

            printf("Committee %s\n", committee.committeeName);

            if (hasEco && !empateEco) {
                winner = bestEco;
                printf("Category eco: Project %s numvotes %d\n", winner.projectName, winner.numVotes);
            } else {
                printf("Category eco: No winner\n");
            }

            if (hasNonEco && !empateNonEco) {
                winner = bestNonEco;
                printf("Category non-eco: Project %s numvotes %d\n", winner.projectName, winner.numVotes);
            } else {
                printf("Category non-eco: No winner\n");
            }

            printf("\n");
        }
    }
}

void processCommand(char *commandNumber, char command, char *param1, char *param2, char *param3, tListC *committeeList) {

    switch (command) {
        case 'C':
            Create(commandNumber, command, param1, (tNumVotes) atoi(param2), committeeList);
            break;
        case 'N':
            New(commandNumber, command, param1, param2, strcmp(param3, "eco") == 0, committeeList);
            break;
        case 'S':
            Stats(commandNumber, command, committeeList);
            break;
        case 'V':
            Vote(commandNumber, command, param1, param2, committeeList);
            break;
        case 'D':
            Disqualify(commandNumber, command, param1, committeeList);
            break;
        case 'R':
            Remove(commandNumber, command, committeeList);
            break;
        case 'W':
            Winners(commandNumber, command, committeeList);
            break;
        default:
            break;
    }
}

void readTasks(char *filename, tListC *committeeList) {
    FILE *f = NULL;
    char *commandNumber, *command, *param1, *param2, *param3;
    const char delimiters[] = " \n\r";
    char buffer[MAX_BUFFER];

    f = fopen(filename, "r");

    if (f != NULL) {

        while (fgets(buffer, MAX_BUFFER, f)) {
            commandNumber = strtok(buffer, delimiters);
            command = strtok(NULL, delimiters);
            param1 = strtok(NULL, delimiters);
            param2 = strtok(NULL, delimiters);
            param3 = strtok(NULL, delimiters);

            processCommand(commandNumber, command[0], param1, param2, param3, committeeList);
        }

        fclose(f);

    } else {
        printf("Cannot open file %s.\n", filename);
    }
}


int main(int nargs, char **args) {

    tListC committeeList;
    char *file_name = "create.txt";

    if (nargs > 1) {
        file_name = args[1];
    } else {
        #ifdef INPUT_FILE
        file_name = INPUT_FILE;
        #endif
    }

    createEmptyListC(&committeeList);
    readTasks(file_name, &committeeList);

    return 0;
}
