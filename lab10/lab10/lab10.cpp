#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include <queue>

void BFSD(int** G, int n, int v, int* DIST, int show) {
    for (int i = 0; i < n; i++) {
        DIST[i] = -1;
    }

    std::queue<int> Q;
    Q.push(v);
    DIST[v] = 0;

    if (show) printf("Обход из вершины %d: ", v + 1);

    while (!Q.empty()) {
        v = Q.front();
        Q.pop();

        if (show) printf("%d ", v + 1);

        for (int i = 0; i < n; i++) {
            if (G[v][i] > 0 && DIST[i] == -1) {
                Q.push(i);
                DIST[i] = DIST[v] + G[v][i];
            }
        }
    }

    if (show) printf("\n");
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Rus");
    srand((unsigned int)time(NULL));

    // По умолчанию: взвешенный (1), неориентированный (0)
    int weighted = 1;
    int directed = 0;
    double prob = -1.0; // -1.0 означает, что вероятность еще не задана

    // Задание 3*: параметры командной строки (-w 1/0 -d 1/0 -p 0.0..1.0)
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-w") == 0 && i + 1 < argc) weighted = atoi(argv[++i]);
        if (strcmp(argv[i], "-d") == 0 && i + 1 < argc) directed = atoi(argv[++i]);
        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) prob = atof(argv[++i]);
    }

    int n;
    printf("Введите количество вершин: ");
    scanf("%d", &n);

    // Если вероятность не передана через командную строку, запрашиваем с клавиатуры
    if (prob < 0.0 || prob > 1.0) {
        printf("Введите вероятность появления ребер (от 0.0 до 1.0): ");
        // Временно переключаем локаль на C, чтобы корректно считывалась точка (например, 0.5)
        setlocale(LC_NUMERIC, "C");
        scanf("%lf", &prob);
        setlocale(LC_ALL, "Rus");

        // Защита от некорректного ввода
        if (prob < 0.0) prob = 0.0;
        if (prob > 1.0) prob = 1.0;
    }

    // Выделение памяти и генерация матрицы смежности
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)calloc(n, sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                G[i][j] = 0;
            }
            else if (!directed && j < i) {
                G[i][j] = G[j][i];
            }
            else {
                // Генерируем случайное вещественное число от 0.0 до 1.0
                double r_val = (double)rand() / RAND_MAX;
                // При r_val < prob ребро создается (при 0.0 - никогда, при 1.0 - всегда)
                if (prob > 0.0 && r_val <= prob) {
                    G[i][j] = weighted ? (rand() % 9 + 1) : 1;
                }
            }
        }
    }

    // Вывод матрицы
    printf("\nМатрица смежности (вероятность %.2f):\n", prob);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%2d ", G[i][j]);
        }
        printf("\n");
    }

    // Задание 1: Поиск расстояний от заданной вершины
    int start;
    printf("\nВведите исходную вершину (1..%d): ", n);
    scanf("%d", &start);
    start--;

    int* DIST = (int*)malloc(n * sizeof(int));
    BFSD(G, n, start, DIST, 1);

    printf("Вектор расстояний DIST:\n");
    for (int i = 0; i < n; i++) {
        printf("До %d: %d\n", i + 1, DIST[i]);
    }

    // Задание 2: Эксцентриситеты, радиус, диаметр, центр и периферия
    int* ecc = (int*)malloc(n * sizeof(int));
    int r = 1000000, d = -1;

    printf("\nЭксцентриситеты:\n");
    for (int i = 0; i < n; i++) {
        BFSD(G, n, i, DIST, 0);
        int max_d = -1;
        for (int j = 0; j < n; j++) {
            if (DIST[j] == -1) { // Если есть недостижимая вершина
                max_d = -1;
                break;
            }
            if (DIST[j] > max_d) max_d = DIST[j];
        }
        ecc[i] = max_d;
        printf("e(%d) = %d\n", i + 1, ecc[i]);

        if (ecc[i] != -1) {
            if (ecc[i] < r) r = ecc[i];
            if (ecc[i] > d) d = ecc[i];
        }
    }

    if (d != -1) {
        printf("\nРадиус r(G) = %d\n", r);
        printf("Диаметр D(G) = %d\n", d);

        printf("Центральные вершины: ");
        for (int i = 0; i < n; i++) if (ecc[i] == r) printf("%d ", i + 1);

        printf("\nПериферийные вершины: ");
        for (int i = 0; i < n; i++) if (ecc[i] == d) printf("%d ", i + 1);
        printf("\n");
    }
    else {
        printf("\nГраф несвязный, радиус и диаметр не определены.\n");
    }

    // Очистка памяти
    for (int i = 0; i < n; i++) free(G[i]);
    free(G);
    free(DIST);
    free(ecc);

    return 0;
}