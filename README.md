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

