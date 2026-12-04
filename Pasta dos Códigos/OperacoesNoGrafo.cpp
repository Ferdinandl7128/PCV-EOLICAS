#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include<time.h>
#include "Graph.h"
#define TAM_Candidatos 2

Graph::Graph() {
    V = 0;
    A = 0;
    printf("Grafo G(V,E) inicializado!\n");
}

Graph::~Graph() {
    printf("Grafo Destruido!\n");
}

int** Graph::Aloca_MatrizINT(int n, int j, int **Md) {
    Md = (int**)malloc(n * sizeof(int*));

    for (int i = 0; i < n; i++) {
        Md[i] = (int*)calloc(j, sizeof(int));
    }
    return Md;
}

void Graph::gerarMatrizADJ(int linhas, int colunas, int **MD) {
    adj = Aloca_MatrizINT(linhas, colunas, MD);

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (MD[i][j] > 0) {
                adj[i][j] = 1;
            } else {
                adj[i][j] = 0;
            }
        }
    }
}

void Graph::NArestas(int l, int c) {
    int i, j, Na = 0;
    for (i = 0; i < l; i++) {
        for (j = 0; j < c; j++) {
            if ((i < j) && (adj[i][j] == 1)) Na++;
        }
    }
    A = Na;
}

void Graph::Mostrar_Grafo() {
    printf("GRAFO G(V,E)\n");
    printf("VERTICES: %d | ARESTAS: %d\n", V, A);

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }

    system("Pause");
}

void Graph::Imprime_Matriz(int n, int tipo) {
    if (tipo == 1) {
        printf("--- Matriz de Distancia ---\n");

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%d ", dist[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("--- Matriz de Adjacencia ---\n");

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%d ", adj[i][j]);
            }
            printf("\n");
        }
    }
}

int Graph::Ent_Grafo(int **Md, const char Arq[15]) { // Metodo para ler um grafo salvo em arquivos
    int C, L, nv, Peso = 0;
    FILE *arquivoGrafo;
    arquivoGrafo = fopen(Arq, "r");

    if (!arquivoGrafo) {
        printf("O arquivo %s nao pode ser aberto\n", Arq);
        getchar();
        exit(1);
    }

    L = 0;
    C = 0;
    fscanf(arquivoGrafo, "%d", &nv);
    Md = Aloca_MatrizINT(nv, nv, Md);

    while (L < nv && fscanf(arquivoGrafo, "%d", &Peso) == 1) {
        if (Peso != -1) {
            Md[L][C] = Peso;
        }

        C++;
        if (C == nv) {
            L++;
            C = 0;
        }
    }

    fclose(arquivoGrafo);
    dist = Md;
    V = nv;
    gerarMatrizADJ(nv, nv, Md);
    NArestas(nv, nv);
    return nv;
}

void Graph::BF_Recursivo(int n, int atual, int nivel, int custo, int visitado[], int caminho[], int melhorCaminho[], int *melhorCusto) {
    if (nivel == n) {
        if (adj[atual][0] == 0) return;

        int total = custo + dist[atual][0];

        if (total < *melhorCusto) {
            *melhorCusto = total;
            for (int i = 0; i < n; i++) {
                melhorCaminho[i] = caminho[i];
            }
        }
        
        return;
    }

    for (int prox = 1; prox < n; prox++) {
        if (!visitado[prox] && adj[atual][prox] == 1) {
            visitado[prox] = 1;
            caminho[nivel] = prox;

            BF_Recursivo(n, prox, nivel + 1, custo + dist[atual][prox],
                         visitado, caminho, melhorCaminho, melhorCusto);

            visitado[prox] = 0;
        }
    }
}

void Graph::percursoForcaBruta() {

    int n = V;
    int *visitado = (int*)calloc(n, sizeof(int));
    int *caminho = (int*)calloc(n, sizeof(int));
    int *melhorCaminho = (int*)calloc(n, sizeof(int));
    int melhorCusto = INT_MAX;

    visitado[0] = 1;
    caminho[0] = 0;

    BF_Recursivo(n, 0, 1, 0, visitado, caminho, melhorCaminho, &melhorCusto);

    if (melhorCusto == INT_MAX) {

        printf("Nenhum percurso completo foi encontrado!\n");

    } else {

        printf("--- Forca Bruta (solucao otima) ---\n");
        printf("Percurso: ");
        for (int i = 0; i < n; i++) {
            printf("%d -> ", melhorCaminho[i]);
        }
        printf("0\n");
        printf("Tempo total: %d min\n", melhorCusto);
    }

    free(visitado);
    free(caminho);
    free(melhorCaminho);
}

void Graph::Guloso(){

    int distanciaTotal = 0;
    int atual = 0;
    int *visitado = (int*)calloc(V, sizeof(int));
    int *percuso = (int*)calloc(V + 1, sizeof(int));

    visitado[0] = 1;
    percuso[0] = 0;
    int menor;

    for(int i = 0; i < V - 1; i ++){
        menor = INT_MAX;
        int proximo = -1;
        for(int j = 0; j < V; j++){

            if(adj[atual][j] == 1 && 
                !visitado[j] &&
                 dist[atual][j] < menor && 
                 atual != j){

                menor = dist[atual][j];
                proximo = j;
            }
        }

        visitado[proximo] = 1;
        percuso[i + 1] = proximo;
        distanciaTotal += menor;
        atual = proximo;
    }


    if(adj[atual][0] != 1){

        printf("Ciclo Não Encontrado Na Heurística Gulosa!\n");
    }

    else{
        
        distanciaTotal += dist[atual][0];
        percuso[V] = 0;
        printf("--- Percurso da Heuristica Gulosa ---\n");
        printf("Tempo Gasto em min: %d\n", distanciaTotal);

        for(int i = 0; i < V + 1; i ++){

            if(i == V){
                
                printf("%d\n", percuso[i]);
                return;
            }

            printf("%d -> ", percuso[i]);
        }
    }

    free(percuso);
    free(visitado);
}

void Graph::GulosoAleatorio(){

    srand(time(NULL));

    int distanciaTotal = 0;
    int atual = 0;
    int *visitado = (int*)calloc(V, sizeof(int));
    int *percuso = (int*)calloc(V + 1, sizeof(int));
    int candidatos[TAM_Candidatos];
    int quantidade;

    visitado[0] = 1;

    for(int i = 0; i < V - 1; i++){

        for(quantidade = 0; quantidade < TAM_Candidatos; quantidade++){
            int menor = INT_MAX;
            int melhor = -1;

            for(int j = 0; j < V; j++){
                if(adj[atual][j] == 1 && !visitado[j] && dist[atual][j] < menor){
                    menor = dist[atual][j];
                    melhor = j;
                }
            }

            if(melhor == -1) break;

            candidatos[quantidade] = melhor;
            visitado[melhor] = 1;
        }

        if(quantidade == 0){

            printf("Rota incompleta: sem vizinho livre a partir de %d\n", atual);
            free(visitado);
            free(percuso);
            return;
        }

        int proximo = candidatos[rand() % quantidade];

        for(int k = 0; k < quantidade; k++){
            if(candidatos[k] != proximo) visitado[candidatos[k]] = 0;
        }

        distanciaTotal += dist[atual][proximo];
        percuso[i + 1] = proximo;
        atual = proximo;
    }

    if(adj[atual][0] != 1){

        printf("Rota incompleta: %d nao tem ligacao com o inicio\n", atual);

    } else {

        distanciaTotal += dist[atual][0];

        printf("--- Percurso na Heuristica Gulosa-Aleatoria ---\n");
        printf("Distancia total: %d\n", distanciaTotal);
        for(int i = 0; i < V + 1; i ++){

            if(i == V){
                
                printf("%d\n", percuso[i]);
                break;
            }

            printf("%d -> ", percuso[i]);
        }
    }

    free(visitado);
    free(percuso);
}
