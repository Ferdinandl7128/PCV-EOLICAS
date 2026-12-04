Otimização de Rotas em Parques Eólicos utilizando Heurísticas

## 📌 Sobre o projeto

Este projeto foi desenvolvido como atividade acadêmica na disciplina de **Estrutura de Dados**, com o objetivo de aplicar conceitos de **Teoria dos Grafos**, **Problema do Caixeiro Viajante (PCV)** e **Heurísticas** em um problema relacionado à manutenção de turbinas eólicas.

O problema consiste em determinar uma rota para que uma equipe de manutenção possa percorrer um conjunto de turbinas eólicas, partindo de uma subestação, visitando cada uma delas exatamente uma vez e retornando ao ponto de partida, buscando minimizar o tempo total de deslocamento.

Como o Problema do Caixeiro Viajante pertence à classe dos problemas NP-difíceis, encontrar a solução ótima pode apresentar elevado custo computacional conforme o número de vértices aumenta. Dessa forma, foram exploradas diferentes abordagens algorítmicas, incluindo Força Bruta e métodos heurísticos, para encontrar soluções para o problema.


🎯 Objetivos

O objetivo principal é implementar e analisar heurísticas capazes de encontrar rotas de baixo custo para a realização de inspeções e manutenções em parques eólicos.

Os objetivos específicos são:

Modelar o problema utilizando um grafo completo ponderado;

Aplicar o Problema do Caixeiro Viajante à situação proposta;

Implementar uma Heurística Gulosa, baseada no Vizinho Mais Próximo;

Implementar uma Heurística Gulosa-Aleatória;

Comparar os resultados obtidos pelas duas abordagens;

Analisar a qualidade das soluções encontradas.


## 🌬️ Modelagem do problema

O problema é representado por meio de um **grafo completo, ponderado e não direcionado**, composto por 12 vértices.

Desses 12 vértices:
- **1 vértice representa a subestação**, que funciona como ponto inicial e final do percurso;
- **11 vértices representam as turbinas eólicas** que devem ser visitadas pela equipe de manutenção.

As arestas representam as possibilidades de deslocamento entre os pontos, enquanto seus pesos correspondem ao **tempo de deslocamento, medido em minutos**.

O objetivo é determinar um percurso que parta da subestação, visite todas as 11 turbinas exatamente uma vez e retorne à subestação, minimizando o tempo total de deslocamento.

### Representação gráfica

![Representação do grafo das turbinas eólicas](grafo_eolicas2.png)

### Características da instância

| Elemento | Quantidade |
|---|---:|
| Vértices | 12 |
| Subestação | 1 |
| Turbinas eólicas | 11 |
| Arestas | 66 |
| Unidade dos pesos | Minutos |

Como o grafo é completo e não direcionado, o número de arestas é:

|E| = 12 * 11/ 2 = 66



🧮 Problema do Caixeiro Viajante (PCV)

O Problema do Caixeiro Viajante, conhecido internacionalmente como Traveling Salesman Problem (TSP), consiste em encontrar um ciclo de menor custo que visite todos os vértices de um grafo exatamente uma vez e retorne ao vértice inicial.

No contexto deste trabalho, a analogia é:

PCV

Problema proposto

Cidades

Turbinas eólicas e subestação

Distâncias entre cidades

Tempos de deslocamento

Caixeiro viajante

Equipe de manutenção

Rota

Percurso de manutenção

Dessa forma, busca-se encontrar um percurso que comece na subestação, passe por todas as turbinas e retorne ao ponto inicial, minimizando a soma dos tempos de deslocamento.

🔍 Métodos de resolução

Foram utilizadas três abordagens para resolver a instância do Problema do Caixeiro Viajante: Força Bruta, Heurística Gulosa e Heurística Gulosa-Aleatória.

1. Força Bruta

O método de Força Bruta consiste em gerar e avaliar todas as possibilidades de percurso, selecionando aquele que apresenta o menor custo total.

Como a subestação é o ponto inicial e final fixo, são consideradas as diferentes ordenações possíveis das 11 turbinas.

A quantidade de percursos possíveis é:

[
(12-1)!=11!
]

[
11!=39.916.800
]

Após avaliar as possibilidades, o algoritmo seleciona o percurso de menor tempo de deslocamento.

Característica: garante a obtenção da solução ótima para a instância, desde que todas as possibilidades válidas sejam avaliadas corretamente. Entretanto, apresenta elevado custo computacional, que cresce rapidamente conforme o número de vértices aumenta.

2. Heurística Gulosa — Vizinho Mais Próximo

A segunda abordagem implementada foi a Heurística Gulosa, utilizando o método do Vizinho Mais Próximo (Nearest Neighbor).

Sua lógica consiste em construir uma solução gradualmente, escolhendo, a cada etapa, o vértice não visitado que apresenta o menor tempo de deslocamento em relação ao vértice atual.

Funcionamento

Escolher a subestação como vértice inicial;

Marcar o vértice como visitado;

Identificar os vértices ainda não visitados;

Escolher o vértice mais próximo do vértice atual;

Adicionar o vértice escolhido ao percurso;

Repetir o processo até visitar todos os vértices;

Retornar à subestação;

Calcular o tempo total do percurso.

Característica: apresenta simplicidade e rapidez de execução. Entretanto, por tomar decisões considerando apenas o menor custo imediato, não garante a obtenção da solução ótima global.

3. Heurística Gulosa-Aleatória

A terceira abordagem é a Heurística Gulosa-Aleatória, que combina a estratégia gulosa com um componente de aleatoriedade.

Nesta implementação, foi utilizada uma Lista Restrita de Candidatos (LRC) com tamanho 2.

Diferentemente da heurística gulosa tradicional, que sempre seleciona o candidato de menor custo, a abordagem gulosa-aleatória considera os dois melhores candidatos disponíveis em cada etapa e realiza uma escolha aleatória entre eles.

Funcionamento

Escolher a subestação como vértice inicial;

Identificar os vértices ainda não visitados;

Selecionar os dois candidatos com os menores tempos de deslocamento;

Formar uma lista restrita de candidatos com esses dois vértices;

Escolher aleatoriamente um dos candidatos;

Adicionar o vértice escolhido ao percurso;

Repetir o processo até visitar todos os vértices;

Retornar à subestação;

Calcular o tempo total do percurso.

Característica: a utilização da lista restrita permite explorar diferentes possibilidades de construção da rota. Como a escolha é aleatória, diferentes execuções podem produzir percursos e resultados distintos.

A estratégia permite explorar alternativas à escolha estritamente gulosa, mas não garante que o resultado seja melhor que o da heurística tradicional.

