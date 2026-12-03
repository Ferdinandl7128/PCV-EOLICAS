#ifndef GRAPH_H
#define GRAPH_H

class Graph {
private:
    int A;
    int V;

public:
    int **adj;
    int **dist;
    int *grau;

    Graph();
    ~Graph();

    int** Aloca_MatrizINT(int n, int j, int **Md);
    void gerarMatrizADJ(int linhas, int colunas, int **MD);
    void NArestas(int l, int c);
    void Mostrar_Grafo();
    void Imprime_Matriz(int n, int tipo);
    int Ent_Grafo(int **Md, const char Arq[15]); 
    
    void BF_Recursivo(int n, int atual, int nivel, int custo, 
                        int visitado[], int caminho[], 
                        int melhorCaminho[], int *melhorCusto);
    void percursoForcaBruta();

    void Guloso();

    void GulosoAleatorio();
};

#endif
