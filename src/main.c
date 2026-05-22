/*
 Топологическая сортировка (алгоритм Кана)
 Представление графа: матрица смежности

 Формат ввода:
 n m
 далее m строк: u v  (ориентированное ребро u -> v), вершины 1..n

 Пример:
 6 6
 1 2
 1 3
 3 4
 2 4
 4 5
 4 6

 Вариант 21
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "Ошибка: ожидается два числа n m\n");
        return 1;
    }
    if (n <= 0) {
        fprintf(stderr, "Ошибка: n должно быть положительным\n");
        return 1;
    }

    /* матрица смежности как одномерный массив размером n*n */
    int *adj = (int*)calloc((size_t)n * n, sizeof(int));
    if (!adj) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        return 1;
    }
    int *indeg = (int*)calloc((size_t)n, sizeof(int));
    if (!indeg) { free(adj); return 1; }

    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) {
            fprintf(stderr, "Ошибка чтения ребра\n");
            free(adj); free(indeg);
            return 1;
        }
        if (u < 1 || u > n || v < 1 || v > n) {
            fprintf(stderr, "Неверные номера вершин: %d %d\n", u, v);
            free(adj); free(indeg);
            return 1;
        }
        u--; v--;
        if (!adj[u * n + v]) {
            adj[u * n + v] = 1;
            indeg[v]++;
        }
    }

    /* очередь для вершин с нулевой степенью захода */
    int *queue = (int*)malloc((size_t)n * sizeof(int));
    int qh = 0, qt = 0;
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) queue[qt++] = i;

    int *order = (int*)malloc((size_t)n * sizeof(int));
    int ord_sz = 0;

    while (qh < qt) {
        int v = queue[qh++];
        order[ord_sz++] = v;
        for (int u = 0; u < n; ++u) {
            if (adj[v * n + u]) {
                adj[v * n + u] = 0;
                indeg[u]--;
                if (indeg[u] == 0) queue[qt++] = u;
            }
        }
    }

    if (ord_sz != n) {
        printf("Граф содержит цикл, топологическая сортировка невозможна\n");
    } else {
        for (int i = 0; i < ord_sz; ++i) {
            if (i) printf(" ");
            printf("%d", order[i] + 1);
        }
        printf("\n");
    }

    free(adj);
    free(indeg);
    free(queue);
    free(order);
    return 0;
}
