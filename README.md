# Analise de Desempenho de Algoritmos de Ordenacao (RGM: 46422111)

Este projeto implementa e avalia o desempenho de três algoritmos de ordenação em C puro (Bubble Sort, Insertion Sort e Quick Sort), focando em metricas de tempo de execucao e contagem de passos (comparacoes/trocas) para diferentes tamanhos de amostra.

## 1. Metodos Implementados e Complexidade

| Metodo | Justificativa | Particao Utilizada | Complexidade no Pior Caso (Escalabilidade Teorica) |
| :---: | :---: | :---: | :---: |
| **Bubble Sort** | Referencia O(N^2), demonstrando a pior escalabilidade. | N/A | O(N^2) |
| **Insertion Sort** | Eficiente em conjuntos de dados quase ordenados, servindo de comparativo. | N/A | O(N^2) |
| **Quick Sort** | Algoritmo mais rapido na pratica, representando a melhor classe de complexidade. | Particao de Lomuto | O(N^2) (Pior caso), O(N log N) (Caso medio) |

## 2. Metodologia de Medicao

* **Linguagem**: C (puro).
* **Politica de Contagem de Passos**: Metricas de Comparacoes (steps_cmp) e Trocas (steps_swap) rastreadas internamente.
* **Medicao de Tempo**: O tempo e reportado em milissegundos (ms), usando a funcao clock().
* **Repeticoes**: Cada caso de teste foi executado 5 vezes, e os resultados abaixo sao a media exata dessas execucoes.
* **Compilacao**: O codigo foi compilado com a flag **-O0** para desativar otimizacoes.

## 3. Resultados Obtidos (Media de 5 Execucoes)

### Teste com RGM (N=8) - Caso Minimo
*Amostras pequenas tem tempo de execucao negligenciavel.*

| Metodo | Tempo Medio (ms) | Comparacoes Medias | Trocas Medias |
| :---: | :---: | :---: | :---: |
| Bubble Sort | 0.000021 | 28.0 | 12.0 |
| Insertion Sort | 0.000006 | 18.4 | 0.0 |
| Quick Sort | 0.000006 | 18.0 | 8.0 |

### Teste com Amostras Aleatorias (N=10000) - Caso Critico

| Metodo | Tempo Medio (ms) | Comparacoes Medias | Trocas Medias |
| :---: | :---: | :---: | :---: |
| Bubble Sort | **258.106880** | **49.989.800** | **25.000.000** |
| Insertion Sort | **64.954600** | **25.000.000** | **0** |
| Quick Sort | **1.349000** | **152.308** | **82.101** |

## 4. Discussao Critica e Conclusao

### a. Escalabilidade (Tempo e Passos)

* **Algoritmos O(N^2) (Bubble/Insertion)**: Os resultados (25M a 50M de passos) e tempos (64ms a 258ms) comprovam que a escalabilidade e ruim, tornando-os inviaveis para grandes volumes.
* **Quick Sort (O(N log N))**: Este algoritmo demonstrou a **melhor escalabilidade**. Com 152 mil comparacoes e um tempo de **1.349 ms**, a eficiencia logaritmica e comprovada.

### b. Conclusao do Melhor Metodo

O **Quick Sort** e inequivocamente o **melhor metodo** para o projeto. Sua eficiencia O(N log N) e superior em ordens de magnitude para amostras grandes, o que e o objetivo principal da analise de algoritmos.
////** jamilly Raiane Duda de Oliveira (46422111).
