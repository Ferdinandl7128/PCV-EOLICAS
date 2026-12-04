# Otimização de Rotas em Parques Eólicos utilizando Heurísticas

## 📌 Sobre o projeto

Este projeto foi desenvolvido como atividade acadêmica na disciplina de **Estrutura de Dados**, com o objetivo de aplicar conceitos de **Teoria dos Grafos**, **Problema do Caixeiro Viajante (PCV)** e **Heurísticas** em um problema relacionado à manutenção de turbinas eólicas.

O problema consiste em determinar uma rota para que uma equipe de manutenção possa percorrer um conjunto de turbinas eólicas, partindo de uma subestação, visitando cada uma delas exatamente uma vez e retornando ao ponto de partida, buscando minimizar o tempo total de deslocamento.

Como o Problema do Caixeiro Viajante pertence à classe dos problemas NP-difíceis, encontrar a solução ótima pode apresentar elevado custo computacional conforme o número de vértices aumenta. Dessa forma, foram exploradas diferentes abordagens algorítmicas, incluindo Força Bruta e métodos heurísticos, para encontrar soluções para o problema.

---

## 🎯 Objetivos

O objetivo principal é implementar e analisar diferentes métodos capazes de encontrar rotas de menor tempo de deslocamento para a realização de inspeções e manutenções em parques eólicos.

Os objetivos específicos são:

- Modelar o problema utilizando um grafo completo ponderado;
- Representar as turbinas eólicas e a subestação como vértices;
- Representar os tempos de deslocamento entre os pontos como arestas ponderadas;
- Aplicar o Problema do Caixeiro Viajante à situação proposta;
- Implementar uma solução utilizando Força Bruta;
- Implementar uma Heurística Gulosa, baseada no Vizinho Mais Próximo;
- Implementar uma Heurística Gulosa-Aleatória, utilizando uma lista restrita de candidatos;
- Comparar os resultados obtidos pelas diferentes abordagens;
- Analisar a qualidade das soluções encontradas.

---

## 🌬️ Modelagem do problema

O problema é representado por meio de um **grafo completo, ponderado e não direcionado**, composto por 12 vértices.

Desses 12 vértices:

- **1 vértice representa a subestação**, que funciona como ponto inicial e final do percurso;
- **11 vértices representam as turbinas eólicas** que devem ser visitadas pela equipe de manutenção.

As arestas representam as possibilidades de deslocamento entre dois pontos, enquanto seus pesos correspondem ao **tempo de deslocamento, medido em minutos**.

O objetivo é determinar um percurso que parta da subestação, visite todas as 11 turbinas exatamente uma vez e retorne à subestação, minimizando o tempo total de deslocamento.

### Características da instância

| Elemento | Quantidade |
|---|---:|
| Vértices | 12 |
| Subestação | 1 |
| Turbinas eólicas | 11 |
| Arestas | 66 |
| Unidade dos pesos | Minutos |

Como o grafo é completo e não direcionado, o número de arestas é calculado por:

\[
|E|=\frac{12(12-1)}{2}=66
\]

### Representação gráfica do parque eólico

A figura abaixo apresenta a modelagem do grafo, representando as turbinas e a subestação como vértices e os possíveis deslocamentos como arestas.

![Representação do grafo das turbinas eólicas](grafo_eolicas2.png)

---

## 🧮 Problema do Caixeiro Viajante (PCV)

O Problema do Caixeiro Viajante, conhecido internacionalmente como *Traveling Salesman Problem (TSP)*, consiste em encontrar um ciclo de menor custo que visite todos os vértices de um grafo exatamente uma vez e retorne ao vértice inicial.

No contexto deste trabalho, a analogia é:

| PCV | Problema proposto |
|---|---|
| Cidades | Turbinas eólicas e subestação |
| Distâncias entre cidades | Tempos de deslocamento |
| Caixeiro viajante | Equipe de manutenção |
| Rota | Percurso de manutenção |

Dessa forma, busca-se encontrar um percurso que comece na subestação, passe por todas as turbinas e retorne ao ponto inicial, minimizando a soma dos tempos de deslocamento.

---

## 🔍 Métodos de resolução

Foram utilizadas três abordagens para resolver a instância do Problema do Caixeiro Viajante: Força Bruta, Heurística Gulosa e Heurística Gulosa-Aleatória.

### 1. Força Bruta

O método de Força Bruta consiste em gerar e avaliar todas as possibilidades de percurso, selecionando aquele que apresenta o menor custo total.

Como a subestação é o ponto inicial e final fixo, são consideradas as diferentes ordenações possíveis das 11 turbinas.

A quantidade de percursos possíveis é:

\[
(12-1)!=11!
\]

\[
11!=39.916.800
\]

Após avaliar as possibilidades, o algoritmo seleciona o percurso de menor tempo de deslocamento.

**Característica:** garante a obtenção da solução ótima para a instância, desde que todas as possibilidades válidas sejam avaliadas corretamente. Entretanto, apresenta elevado custo computacional, que cresce rapidamente conforme o número de vértices aumenta.

### 2. Heurística Gulosa — Vizinho Mais Próximo

A segunda abordagem implementada foi a **Heurística Gulosa**, utilizando o método do Vizinho Mais Próximo (*Nearest Neighbor*).

Sua lógica consiste em construir uma solução gradualmente, escolhendo, a cada etapa, o vértice não visitado que apresenta o menor tempo de deslocamento em relação ao vértice atual.

**Funcionamento:**

1. Escolher a subestação como vértice inicial;
2. Marcar o vértice como visitado;
3. Identificar os vértices ainda não visitados;
4. Escolher o vértice mais próximo do vértice atual;
5. Adicionar o vértice escolhido ao percurso;
6. Repetir o processo até visitar todos os vértices;
7. Retornar à subestação;
8. Calcular o tempo total do percurso.

**Característica:** apresenta simplicidade e rapidez de execução. Entretanto, por tomar decisões considerando apenas o menor custo imediato, não garante a obtenção da solução ótima global.

### 3. Heurística Gulosa-Aleatória

A terceira abordagem é a **Heurística Gulosa-Aleatória**, que combina a estratégia gulosa com um componente de aleatoriedade.

Nesta implementação, foi utilizada uma **Lista Restrita de Candidatos (LRC) com tamanho 2**.

Diferentemente da heurística gulosa tradicional, que sempre seleciona o candidato de menor custo, a abordagem gulosa-aleatória considera os dois melhores candidatos disponíveis em cada etapa e realiza uma escolha aleatória entre eles.

**Funcionamento:**

1. Escolher a subestação como vértice inicial;
2. Identificar os vértices ainda não visitados;
3. Selecionar os dois candidatos com os menores tempos de deslocamento;
4. Formar uma lista restrita de candidatos com esses dois vértices;
5. Escolher aleatoriamente um dos candidatos;
6. Adicionar o vértice escolhido ao percurso;
7. Repetir o processo até visitar todos os vértices;
8. Retornar à subestação;
9. Calcular o tempo total do percurso.

**Característica:** a utilização da lista restrita permite explorar diferentes possibilidades de construção da rota. Como a escolha é aleatória, diferentes execuções podem produzir percursos e resultados distintos.

A estratégia permite explorar alternativas à escolha estritamente gulosa, mas não garante que o resultado seja melhor que o da heurística tradicional.

---

## 📊 Resultados e análise

Foram realizados testes utilizando as três abordagens de resolução. Na Heurística Gulosa-Aleatória, foram executadas várias tentativas, permitindo observar diferentes resultados devido ao componente aleatório.

Os resultados encontrados foram:

| Método | Resultado | Tempo |
|---|---|---:|
| Força Bruta | Solução ótima | **316 min** |
| Heurística Gulosa | Solução encontrada | **354 min** |
| Gulosa-Aleatória | Melhor caso encontrado | **343 min** |
| Gulosa-Aleatória | Pior caso encontrado | **544 min** |

### 1. Força Bruta — 316 minutos

**Percurso encontrado:**

```text
0 → 1 → 3 → 4 → 11 → 2 → 7 → 9 → 6 → 8 → 5 → 10 → 0
```

![Percurso encontrado pela Força Bruta](grafo_melhor_caminho.png)

### 2. Heurística Gulosa — 354 minutos

**Percurso encontrado:**

```text
0 → 8 → 6 → 9 → 7 → 2 → 11 → 1 → 3 → 4 → 10 → 5 → 0
```

![Percurso encontrado pela Heurística Gulosa](Caminho_Guloso.png)

### 3. Heurística Gulosa-Aleatória — Melhor caso: 343 minutos

**Percurso encontrado:**

```text
0 → 8 → 6 → 9 → 7 → 2 → 11 → 4 → 3 → 1 → 5 → 10 → 0
```

![Melhor percurso encontrado pela Heurística Gulosa-Aleatória](<Caminho_GulosoAleatorio(Melhor).png>)

### 4. Heurística Gulosa-Aleatória — Pior caso: 544 minutos

**Percurso encontrado:**

```text
0 → 8 → 6 → 11 → 2 → 9 → 5 → 1 → 4 → 10 → 3 → 7 → 0
```

![Pior percurso encontrado pela Heurística Gulosa-Aleatória](<Caminho_GulosoAleatorio(Pior).png>)

### Análise comparativa

O método de Força Bruta encontrou a solução de menor custo, com um tempo total de 316 minutos, servindo como referência para avaliar a qualidade das soluções heurísticas.

A Heurística Gulosa encontrou um percurso de 354 minutos, apresentando uma diferença de 38 minutos em relação à solução ótima.

Já a Heurística Gulosa-Aleatória apresentou resultados distintos entre as execuções. Seu melhor resultado foi de 343 minutos, enquanto o pior resultado encontrado foi de 544 minutos.

Esses resultados demonstram que a introdução de aleatoriedade permite explorar diferentes percursos, mas também pode levar a soluções de qualidade inferior.

### Desvio em relação à solução ótima

Considerando os 316 minutos encontrados pela Força Bruta como referência, podemos calcular o desvio percentual das soluções:

\[
Desvio(\%)=\frac{Custo-Custo_{ótimo}}{Custo_{ótimo}}\times100
\]

| Método | Tempo | Desvio em relação ao ótimo |
|---|---:|---:|
| Força Bruta | 316 min | 0% |
| Gulosa | 354 min | 12,03% |
| Gulosa-Aleatória (melhor) | 343 min | 8,54% |
| Gulosa-Aleatória (pior) | 544 min | 72,15% |

O melhor resultado da Heurística Gulosa-Aleatória apresentou um desvio menor que o resultado da Heurística Gulosa, indicando que, em algumas execuções, a escolha aleatória entre os dois melhores candidatos pode proporcionar percursos mais eficientes.

Por outro lado, o pior resultado evidencia que a aleatoriedade também pode prejudicar a qualidade da solução.

---

## 💻 Tecnologias utilizadas

- **C++:** implementação das estruturas de dados e dos algoritmos;
- **Python:** modelagem e visualização gráfica;
- **NetworkX:** criação e manipulação de grafos;
- **Matplotlib:** representação visual dos grafos;
- **Git e GitHub:** versionamento e armazenamento do projeto.

---

## 📁 Estrutura do repositório

```text
.
├── README.md
├── Pasta dos Códigos/
│   ├── Grafo.h
│   ├── OperacoesNoGrafo.cpp
│   └── main.cpp
├── Caminho_Guloso.png
├── Caminho_GulosoAleatorio(Melhor).png
├── Caminho_GulosoAleatorio(Pior).png
├── Eolicas.txt
├── grafo_eolicas2.png
└── grafo_melhor_caminho.png
```

### Descrição dos arquivos

- **Grafo.h:** declaração da classe e dos atributos relacionados à estrutura do grafo.
- **OperacoesNoGrafo.cpp:** implementação das operações e funcionalidades relacionadas ao grafo e aos algoritmos.
- **main.cpp:** arquivo principal, responsável pela execução do programa.
- **Eolicas.txt:** arquivo com os dados da instância utilizada.
- **grafo_eolicas2.png:** representação visual do grafo utilizado no problema.
- **grafo_melhor_caminho.png:** representação do percurso encontrado pela Força Bruta.
- **Caminho_Guloso.png:** representação do percurso encontrado pela Heurística Gulosa.
- **Caminho_GulosoAleatorio(Melhor).png:** representação do melhor percurso encontrado pela Heurística Gulosa-Aleatória.
- **Caminho_GulosoAleatorio(Pior).png:** representação do pior percurso encontrado pela Heurística Gulosa-Aleatória.

---

## ⚙️ Como executar o projeto

### Pré-requisitos

Para compilar e executar a implementação em C++, é necessário possuir:

- Compilador C++ (G++);
- Terminal ou ambiente de desenvolvimento compatível.

### 1. Clonar o repositório

```bash
git clone URL_DO_REPOSITORIO
```

### 2. Entrar no diretório do projeto

```bash
cd NOME_DO_REPOSITORIO
```

### 3. Compilar os arquivos

Considerando que os arquivos C++ estão dentro da pasta `Pasta dos Códigos`, utilize:

```bash
g++ -std=c++17 -Wall -Wextra "Pasta dos Códigos/main.cpp" "Pasta dos Códigos/OperacoesNoGrafo.cpp" -o programa
```

O arquivo `Grafo.h` não precisa ser compilado separadamente, pois é incluído pelos arquivos `.cpp` que o utilizam.

### 4. Executar o programa

**Linux:**

```bash
./programa
```

**Windows:**

```bash
programa.exe
```

---

## 🧠 Conceitos estudados

Durante o desenvolvimento do trabalho, foram utilizados e estudados os seguintes conceitos:

- Teoria dos Grafos;
- Grafos completos;
- Grafos ponderados;
- Grafos não direcionados;
- Matriz de adjacência;
- Problema do Caixeiro Viajante;
- Otimização Combinatória;
- Algoritmos de busca exaustiva;
- Heurísticas construtivas;
- Heurística Gulosa;
- Vizinho Mais Próximo;
- Heurística Gulosa-Aleatória;
- Lista Restrita de Candidatos;
- Aleatoriedade na construção de soluções;
- Complexidade computacional;
- Análise e comparação de soluções.

---

## 👥 Integrantes

Trabalho desenvolvido por uma equipe composta por quatro integrantes.

- Integrante 1
- Integrante 2
- Integrante 3
- Integrante 4

---

## 📚 Referências

- MUNARI, Pedro. **Heurística do Vizinho Mais Próximo, Problema do Caixeiro Viajante, Pesquisa Operacional**. UFSCar. YouTube, 30 mar. 2022. Disponível em: https://www.youtube.com/watch?v=tEryMeECijE. Acesso em: 2 dez. 2026.
- CORMEN, Thomas H. et al. **Introduction to Algorithms**. MIT Press.

---

## 📝 Conclusão

O desenvolvimento deste trabalho possibilitou aplicar conceitos de Estrutura de Dados e Teoria dos Grafos em um problema relacionado à manutenção de turbinas eólicas.

A modelagem por meio de um grafo completo ponderado permitiu representar as turbinas e a subestação, utilizando os tempos de deslocamento como pesos das arestas. A partir dessa representação, o problema foi tratado como uma instância do Problema do Caixeiro Viajante.

A implementação dos métodos de Força Bruta, Heurística Gulosa e Heurística Gulosa-Aleatória possibilitou estudar diferentes estratégias de resolução. Enquanto a Força Bruta permite encontrar a solução ótima por meio da avaliação exaustiva dos percursos, as heurísticas constroem soluções com estratégias mais simples, reduzindo a necessidade de explorar todas as possibilidades.

Os resultados demonstraram que a Heurística Gulosa-Aleatória, utilizando uma lista restrita de dois candidatos, conseguiu encontrar uma solução de 343 minutos, inferior aos 354 minutos obtidos pela Heurística Gulosa. Entretanto, também apresentou resultados piores em outras execuções, evidenciando a influência da aleatoriedade na qualidade das soluções.

Por fim, o trabalho permitiu compreender as diferenças entre métodos exatos e heurísticos, além de demonstrar a importância das estruturas de dados e dos algoritmos na resolução de problemas de otimização combinatória.
