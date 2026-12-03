#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"

int main() {
    system("cls");
    int opc;
    Graph grafo;
    int **Md = NULL;
    int vertices = grafo.Ent_Grafo(Md, "Eolicas.txt");

    do {
        system("cls");
        opc = 0;
        printf("1 - Mostrar Grafo\n2 - Heurística Gulosa\n3 - Heurística Gulosa-Aleatória\n0 - SAIR\nSelecione opcao: ");
        scanf("%d", &opc);
        switch (opc) {

            case 1:
                int tipo;
                printf("Tipo (1- distancia | 2 - adjacencia): ");
                scanf("%d", &tipo);

                grafo.Imprime_Matriz(vertices, tipo);
                break;

            case 2:
            
                grafo.Guloso();
                break;

            case 3:
                grafo.GulosoAleatorio();
                break;

            case 0:
                printf("PROGRAMA ENCERRADO!\n");
                break;

            default:
                printf("Opcao Invalida!\n");
        }

        system("Pause");
        
    } while (opc != 0);

    return 0;
}
