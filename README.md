# Otimização de Rotas em Parques Eólicos utilizando Heurísticas

## 📌 Sobre o projeto

Este projeto foi desenvolvido como atividade acadêmica na área de **Otimização Combinatória**, com o objetivo de aplicar conceitos de **Teoria dos Grafos**, **Problema do Caixeiro Viajante (PCV)** e **Heurísticas** na resolução de um problema relacionado à manutenção de turbinas eólicas.

O problema consiste em determinar uma rota para que uma equipe de manutenção possa visitar um conjunto de turbinas eólicas, passando por cada uma delas uma única vez e retornando ao ponto de partida, buscando minimizar a distância total percorrida.

Como o Problema do Caixeiro Viajante pertence à classe de problemas **NP-difíceis**, encontrar a solução ótima para instâncias maiores pode apresentar um custo computacional elevado. Dessa forma, foram utilizadas heurísticas construtivas para encontrar boas soluções em tempo computacional reduzido.

---

## 🎯 Objetivo

O objetivo principal do trabalho é desenvolver e analisar heurísticas capazes de encontrar uma rota de baixo custo para a realização de inspeções/manutenções em um conjunto de turbinas eólicas.

Especificamente, o projeto busca:

- Modelar o problema utilizando um **grafo completo ponderado**;
- Representar as turbinas eólicas como vértices do grafo;
- Representar as distâncias entre as turbinas como arestas ponderadas;
- Aplicar o **Problema do Caixeiro Viajante (PCV)** ao problema;
- Implementar uma **Heurística Gulosa (Vizinho Mais Próximo)**;
- Implementar uma **Heurística Gulosa-Aleatória**;
- Comparar as soluções obtidas pelas heurísticas;
- Analisar a qualidade das soluções e o custo computacional dos métodos.

---

## 🌬️ Modelagem do problema

O parque eólico é representado por meio de um **grafo completo ponderado**:

- **Vértices:** representam as turbinas eólicas;
- **Arestas:** representam possíveis deslocamentos entre duas turbinas;
- **Pesos das arestas:** representam a distância entre as turbinas;
- **Grafo completo:** existe uma conexão entre todos os pares de turbinas.

Para este trabalho, foram consideradas **12 turbinas eólicas**, portanto:

\[
|V| = 12
\]

Como o grafo é completo e não direcionado, existe uma aresta entre cada par de vértices.

O objetivo é encontrar um ciclo que:

1. Comece em uma turbina;
2. Visite todas as demais turbinas exatamente uma vez;
3. Retorne à turbina inicial;
4. Minimize a distância total percorrida.

---

## 🧮 Problema do Caixeiro Viajante

O problema pode ser formulado como uma instância do **Problema do Caixeiro Viajante (PCV)**, conhecido em inglês como **Traveling Salesman Problem (TSP)**.

Dado um conjunto de cidades ou pontos e as distâncias entre eles, o PCV busca determinar o ciclo de menor custo que visita cada ponto exatamente uma vez e retorna ao ponto inicial.

No contexto deste trabalho:

> **Cidades → Turbinas eólicas**  
> **Distâncias entre cidades → Distâncias entre turbinas**  
> **Caixeiro → Equipe de manutenção**

Assim, uma solução pode ser representada por uma sequência de vértices:

```text
0 → 5 → 3 → 8 → 1 → 10 → 7 → 2 → 11 → 4 → 9 → 6 → 0
```

O custo da solução corresponde à soma das distâncias de todas as arestas utilizadas no percurso.

---

# 🔎 Heurística Gulosa

A primeira abordagem implementada foi uma **Heurística Gulosa**, baseada no método do **Vizinho Mais Próximo (Nearest Neighbor)**.

A ideia é construir a solução gradualmente. A partir do vértice atual, o algoritmo escolhe sempre o vértice não visitado que apresenta a menor distância.

### Funcionamento

1. Escolher o vértice inicial;
2. Marcar o vértice como visitado;
3. Procurar o vértice não visitado mais próximo;
4. Adicionar esse vértice ao percurso;
5. Repetir o processo até que todos os vértices tenham sido visitados;
6. Retornar ao vértice inicial;
7. Calcular a distância total do percurso.

### Exemplo

Considerando que o percurso começa na turbina `0`:

```text
0 → 3 → 5 → 8 → 2 → ... → 0
```

Em cada etapa, o algoritmo escolhe localmente a menor distância disponível.

### Característica

A principal vantagem da heurística gulosa é sua **simplicidade e rapidez**. Entretanto, como cada decisão é tomada considerando apenas o melhor movimento naquele momento, o algoritmo pode ficar preso a uma solução que não é globalmente ótima.

---

# 🎲 Heurística Gulosa-Aleatória

A segunda abordagem utilizada foi a **Heurística Gulosa-Aleatória**, que combina o comportamento da heurística gulosa com um componente de aleatoriedade.

Diferentemente da heurística gulosa tradicional, o algoritmo não necessariamente escolhe sempre o vizinho de menor distância. Em vez disso, são considerados candidatos com boas características e uma escolha é realizada de forma aleatória entre eles.

Essa estratégia permite explorar diferentes regiões do espaço de soluções.

### Funcionamento geral

1. Escolher o vértice inicial;
2. Identificar os vértices ainda não visitados;
3. Ordenar ou selecionar os melhores candidatos;
4. Formar uma lista de candidatos;
5. Escolher aleatoriamente um candidato dessa lista;
6. Adicionar o vértice ao percurso;
7. Repetir até visitar todos os vértices;
8. Retornar ao vértice inicial;
9. Calcular o custo total.

Uma das principais vantagens dessa abordagem é que **execuções diferentes podem produzir soluções diferentes**, permitindo explorar alternativas que a heurística puramente gulosa poderia não encontrar.

---

# 💻 Implementação

O algoritmo foi desenvolvido utilizando **C/C++**, trabalhando diretamente com a matriz de distâncias fornecida para o problema.

A matriz representa os pesos das arestas do grafo:

```text
      0   1   2   3   ...
0     0  30  45  50   ...
1    30   0  ...
2    45   ...
3    50   ...
...
```

Onde:

```text
matriz[i][j]
```

representa a distância entre a turbina `i` e a turbina `j`.

O programa realiza a leitura da quantidade de vértices e da matriz de distâncias e, posteriormente, executa as heurísticas para obter os respectivos percursos e custos.

---

# 📊 Resultados

Para a instância utilizada no trabalho, contendo **12 vértices**, a heurística gulosa foi capaz de construir uma rota válida passando por todas as turbinas e retornando ao ponto inicial.

A solução obtida apresentou custo total de:

```text
354
```

O percurso encontrado pela heurística é apresentado pelo programa juntamente com o custo total da rota.

A heurística gulosa-aleatória também é executada para permitir a comparação entre diferentes soluções obtidas pelo processo de construção.

> Os resultados podem variar entre execuções da heurística gulosa-aleatória devido ao componente aleatório presente no algoritmo.

---

# 📈 Comparação das heurísticas

| Característica | Gulosa | Gulosa-Aleatória |
|---|---|---|
| Estratégia | Escolhe sempre o melhor candidato atual | Escolhe aleatoriamente entre bons candidatos |
| Aleatoriedade | Não | Sim |
| Resultado | Determinístico para o mesmo início | Pode variar entre execuções |
| Implementação | Simples | Mais elaborada |
| Exploração de soluções | Baixa | Maior |
| Velocidade | Alta | Alta, dependendo da implementação |
| Possibilidade de escapar de escolhas ruins | Baixa | Maior |

A utilização das duas abordagens permite observar uma diferença importante entre **exploração** e **ganância** na construção de soluções para problemas combinatórios.

---

# 🧠 Conceitos estudados

Para o desenvolvimento do projeto foram utilizados conceitos relacionados a:

- Teoria dos Grafos;
- Grafos completos;
- Grafos ponderados;
- Matriz de adjacência;
- Problema do Caixeiro Viajante (PCV);
- Otimização Combinatória;
- Heurísticas;
- Heurísticas construtivas;
- Heurística Gulosa;
- Vizinho Mais Próximo;
- Heurística Gulosa-Aleatória;
- Busca no espaço de soluções;
- Complexidade computacional;
- Análise de soluções.

---

# 🛠️ Tecnologias utilizadas

- **C/C++** — implementação dos algoritmos;
- **Python** — modelagem e visualização do grafo;
- **NetworkX** — criação e manipulação do grafo;
- **Matplotlib** — visualização gráfica;
- **Git/GitHub** — versionamento e organização do projeto.

---

# 👥 Integrantes

O trabalho foi desenvolvido por quatro integrantes:

- **Nome 1**
- **Nome 2**
- **Nome 3**
- **Nome 4**

---

# 📁 Organização do projeto

```text
.
├── README.md
├── dados/
│   └── instancia.txt
├── src/
│   ├── gulosa.cpp
│   └── gulosa_aleatoria.cpp
├── python/
│   └── grafo.py
└── resultados/
    └── resultados.txt
```

A organização pode ser adaptada de acordo com a estrutura final do projeto.

---

# 🚀 Como executar

Clone o repositório:

```bash
git clone URL_DO_REPOSITORIO
```

Entre no diretório:

```bash
cd nome-do-projeto
```

Compile o programa:

```bash
g++ src/gulosa.cpp -o gulosa
```

Execute:

```bash
./gulosa
```

Para a heurística gulosa-aleatória:

```bash
g++ src/gulosa_aleatoria.cpp -o gulosa_aleatoria
```

```bash
./gulosa_aleatoria
```

---

# 📚 Referências

- PEDRO MUNARI. **Heurística do Vizinho Mais Próximo, Problema do Caixeiro Viajante, Pesquisa Operacional**. UFSCar, YouTube, 30 mar. 2022.
- CORMEN, Thomas H. et al. **Introduction to Algorithms**. MIT Press.
- GOLDBARG, Marco Cesar; LUNA, Henrique Pacca L. **Otimização Combinatória e Programação Linear: Modelos e Algoritmos**.
- Materiais e conteúdos disponibilizados na disciplina.

---

# 📌 Conclusão

O desenvolvimento deste trabalho permitiu aplicar conceitos de **Otimização Combinatória e Teoria dos Grafos** a um problema prático relacionado à manutenção de turbinas eólicas.

A modelagem como um **Problema do Caixeiro Viajante** possibilitou representar as turbinas como vértices e as distâncias entre elas como pesos das arestas. A partir dessa representação, foram implementadas duas estratégias heurísticas: a **Gulosa**, baseada no Vizinho Mais Próximo, e a **Gulosa-Aleatória**, que introduz aleatoriedade na escolha dos candidatos.

Os resultados demonstram como heurísticas podem produzir soluções de boa qualidade para problemas combinatórios sem a necessidade de explorar exaustivamente todas as possíveis soluções. Dessa forma, o projeto também evidencia a importância das heurísticas como ferramentas práticas para problemas de otimização em que métodos exatos podem apresentar elevado custo computacional.
