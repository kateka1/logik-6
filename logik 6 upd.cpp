#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct {
    int n;
    int** mat;
    Node** adj;
    char** labels;
} Graph;

// --- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---

Graph* createGraph(int n) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->n = n;
    g->mat = (int**)malloc(n * sizeof(int*));
    g->adj = (Node**)malloc(n * sizeof(Node*));
    g->labels = (char**)malloc(n * sizeof(char*));

    for (int i = 0; i < n; i++) {
        g->mat[i] = (int*)calloc(n, sizeof(int));
        g->adj[i] = NULL;
        g->labels[i] = (char*)malloc(32 * sizeof(char));
        sprintf(g->labels[i], "v%d", i + 1);
    }
    return g;
}

void clearAdjList(Graph* g) {
    for (int i = 0; i < g->n; i++) {
        Node* curr = g->adj[i];
        while (curr) {
            Node* tmp = curr;
            curr = curr->next;
            free(tmp);
        }
        g->adj[i] = NULL;
    }
}

void addEdgeToList(Node** head, int v) {
    Node* curr = *head;
    while (curr) {
        if (curr->vertex == v) return;
        curr = curr->next;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    }
    else {
        curr = *head;
        while (curr->next) curr = curr->next;
        curr->next = newNode;
    }
}

void matrixToAdjList(Graph* g) {
    clearAdjList(g);
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            if (g->mat[i][j] != 0) {
                addEdgeToList(&g->adj[i], j);
            }
        }
    }
}

void freeGraph(Graph* g) {
    if (!g) return;
    clearAdjList(g);
    for (int i = 0; i < g->n; i++) {
        free(g->mat[i]);
        free(g->labels[i]);
    }
    free(g->mat);
    free(g->adj);
    free(g->labels);
    free(g);
}

// 1) Генерация количества вершин с заданной вероятностью probVert (0..100%)
int generateVertexCount(int maxN, int probVert) {
    int count = 0;
    for (int i = 0; i < maxN; i++) {
        if ((rand() % 100) < probVert) {
            count++;
        }
    }
    if (count < 2) count = 2; // Минимум 2 вершины для корректной работы операций
    return count;
}

// 1) Генерация рёбер с произвольной вероятностью probEdge (0..100%)
void generateRandomGraph(Graph* g, int probEdge) {
    for (int i = 0; i < g->n; i++) {
        g->mat[i][i] = 0;
        for (int j = i + 1; j < g->n; j++) {
            int edge = ((rand() % 100) < probEdge) ? 1 : 0;
            g->mat[i][j] = edge;
            g->mat[j][i] = edge;
        }
    }
    matrixToAdjList(g);
}

void printMatrix(Graph* g, const char* title) {
    printf("\n--- %s (Матрица смежности, вершин: %d) ---\n", title, g->n);
    if (g->n == 0) {
        printf("Граф пуст.\n");
        return;
    }
    printf("%8s", "");
    for (int i = 0; i < g->n; i++) {
        printf("%7s", g->labels[i]);
    }
    printf("\n");
    for (int i = 0; i < g->n; i++) {
        printf("%8s", g->labels[i]);
        for (int j = 0; j < g->n; j++) {
            printf("%7d", g->mat[i][j]);
        }
        printf("\n");
    }
}

void printAdjList(Graph* g, const char* title) {
    printf("\n--- %s (Списки смежности) ---\n", title);
    if (g->n == 0) {
        printf("Граф пуст.\n");
        return;
    }
    for (int i = 0; i < g->n; i++) {
        printf("%6s (№%d): ", g->labels[i], i + 1);
        Node* curr = g->adj[i];
        if (!curr) {
            printf("нет смежных вершин");
        }
        while (curr) {
            printf("%s ", g->labels[curr->vertex]);
            curr = curr->next;
        }
        printf("\n");
    }
}

// --- ЗАДАНИЕ 2: УНАРНЫЕ ОПЕРАЦИИ (МАТРИЦЫ) ---

// 2) Отождествление (allowLoop = 1 -> петля сохраняется) и стягивание (allowLoop = 0 -> без петли)
Graph* identifyMatrix(Graph* g, int u, int v, int allowLoop) {
    if (u > v) { int t = u; u = v; v = t; }
    Graph* res = createGraph(g->n - 1);

    int idx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        if (i == u) sprintf(res->labels[idx], "%s_%s", g->labels[u], g->labels[v]);
        else strcpy(res->labels[idx], g->labels[i]);
        idx++;
    }

    int r = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        int c = 0;
        for (int j = 0; j < g->n; j++) {
            if (j == v) continue;

            if (i == u && j == u) {
                // По правилу: при отождествлении смежных вершин ребро между ними становится петлёй
                if (allowLoop && (g->mat[u][v] || g->mat[u][u] || g->mat[v][v])) {
                    res->mat[r][c] = 1;
                }
                else {
                    res->mat[r][c] = 0;
                }
            }
            else if (i == j) {
                res->mat[r][c] = g->mat[i][i];
            }
            else if (i == u) {
                res->mat[r][c] = (g->mat[u][j] || g->mat[v][j]) ? 1 : 0;
            }
            else if (j == u) {
                res->mat[r][c] = (g->mat[i][u] || g->mat[i][v]) ? 1 : 0;
            }
            else {
                res->mat[r][c] = g->mat[i][j];
            }
            c++;
        }
        r++;
    }
    return res;
}

// 3) Расщепление (клонирование) вершины u с делением рёбер ровно пополам (матрица)
Graph* splitMatrix(Graph* g, int u) {
    int newN = g->n + 1;
    int vNew = newN - 1;
    Graph* res = createGraph(newN);

    for (int i = 0; i < g->n; i++) {
        strcpy(res->labels[i], g->labels[i]);
    }
    sprintf(res->labels[u], "%s'", g->labels[u]);
    sprintf(res->labels[vNew], "%s''", g->labels[u]);

    // Копируем все рёбра, не инцидентные вершине u
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            if (i != u && j != u) {
                res->mat[i][j] = g->mat[i][j];
            }
        }
    }

    // Считаем общее количество смежных вершин (степень u без петли)
    int deg = 0;
    for (int j = 0; j < g->n; j++) {
        if (j != u && g->mat[u][j]) deg++;
    }

    int half = deg / 2;
    int count = 0;
    // Первая половина рёбер идёт вершине v', вторая половина — клону v''
    for (int j = 0; j < g->n; j++) {
        if (j != u && g->mat[u][j]) {
            if (count < half) {
                res->mat[u][j] = res->mat[j][u] = 1;
            }
            else {
                res->mat[vNew][j] = res->mat[j][vNew] = 1;
            }
            count++;
        }
    }

    // Если у u была петля, сохраняем её на v'
    if (g->mat[u][u]) {
        res->mat[u][u] = 1;
    }

    // Соединяем обе вершины ребром
    res->mat[u][vNew] = res->mat[vNew][u] = 1;

    printf("  [Матрица] Всего инцидентных рёбер было: %d -> к %s ушло %d, к %s ушло %d (+ ребро между ними).\n",
        deg, res->labels[u], half, res->labels[vNew], deg - half);

    return res;
}

// --- ЗАДАНИЕ 2*: УНАРНЫЕ ОПЕРАЦИИ (СПИСКИ СМЕЖНОСТИ) ---

int areAdjacentInList(Graph* g, int u, int v) {
    Node* curr = g->adj[u];
    while (curr) {
        if (curr->vertex == v) return 1;
        curr = curr->next;
    }
    return 0;
}

// 2) Отождествление (allowLoop = 1 -> с петлёй) и стягивание (allowLoop = 0 -> без петли) в списках
Graph* identifyAdjList(Graph* g, int u, int v, int allowLoop) {
    if (u > v) { int t = u; u = v; v = t; }
    Graph* res = createGraph(g->n - 1);

    int idx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        if (i == u) sprintf(res->labels[idx], "%s_%s", g->labels[u], g->labels[v]);
        else strcpy(res->labels[idx], g->labels[i]);
        idx++;
    }

    int hasLoop = allowLoop && (areAdjacentInList(g, u, v) || areAdjacentInList(g, u, u) || areAdjacentInList(g, v, v));

    int newIdx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;

        if (i == u) {
            if (hasLoop) {
                addEdgeToList(&res->adj[newIdx], newIdx); // Добавляем петлю
            }
            Node* curr = g->adj[u];
            while (curr) {
                if (curr->vertex != u && curr->vertex != v) {
                    int mapped = (curr->vertex > v) ? curr->vertex - 1 : curr->vertex;
                    addEdgeToList(&res->adj[newIdx], mapped);
                }
                curr = curr->next;
            }
            curr = g->adj[v];
            while (curr) {
                if (curr->vertex != u && curr->vertex != v) {
                    int mapped = (curr->vertex > v) ? curr->vertex - 1 : curr->vertex;
                    addEdgeToList(&res->adj[newIdx], mapped);
                }
                curr = curr->next;
            }
        }
        else {
            Node* curr = g->adj[i];
            while (curr) {
                int target = curr->vertex;
                if (target == v) target = u;
                int mapped = (target > v) ? target - 1 : target;
                addEdgeToList(&res->adj[newIdx], mapped);
                curr = curr->next;
            }
        }
        newIdx++;
    }
    return res;
}

// 3) Расщепление (клонирование) вершины u с делением рёбер ровно пополам (списки смежности)
Graph* splitAdjList(Graph* g, int u) {
    int newN = g->n + 1;
    int vNew = newN - 1;
    Graph* res = createGraph(newN);

    for (int i = 0; i < g->n; i++) strcpy(res->labels[i], g->labels[i]);
    sprintf(res->labels[u], "%s'", g->labels[u]);
    sprintf(res->labels[vNew], "%s''", g->labels[u]);

    // Копируем все связи, не касающиеся u
    for (int i = 0; i < g->n; i++) {
        if (i == u) continue;
        Node* curr = g->adj[i];
        while (curr) {
            if (curr->vertex != u) {
                addEdgeToList(&res->adj[i], curr->vertex);
            }
            curr = curr->next;
        }
    }

    // Считаем количество соседей u
    int deg = 0;
    Node* curr = g->adj[u];
    while (curr) {
        if (curr->vertex != u) deg++;
        curr = curr->next;
    }

    int half = deg / 2;
    int count = 0;
    curr = g->adj[u];
    while (curr) {
        int neighbor = curr->vertex;
        if (neighbor == u) {
            addEdgeToList(&res->adj[u], u); // Сохраняем петлю, если была
        }
        else {
            if (count < half) {
                addEdgeToList(&res->adj[u], neighbor);
                addEdgeToList(&res->adj[neighbor], u);
            }
            else {
                addEdgeToList(&res->adj[vNew], neighbor);
                addEdgeToList(&res->adj[neighbor], vNew);
            }
            count++;
        }
        curr = curr->next;
    }

    // Соединяем v' и v'' между собой
    addEdgeToList(&res->adj[u], vNew);
    addEdgeToList(&res->adj[vNew], u);

    printf("  [Списки] Всего инцидентных рёбер было: %d -> к %s ушло %d, к %s ушло %d (+ ребро между ними).\n",
        deg, res->labels[u], half, res->labels[vNew], deg - half);

    return res;
}

// --- ЗАДАНИЕ 3: БИНАРНЫЕ ОПЕРАЦИИ ---

Graph* unionGraphs(Graph* g1, Graph* g2) {
    int maxN = (g1->n > g2->n) ? g1->n : g2->n;
    Graph* res = createGraph(maxN);
    for (int i = 0; i < maxN; i++) {
        for (int j = 0; j < maxN; j++) {
            int e1 = (i < g1->n && j < g1->n) ? g1->mat[i][j] : 0;
            int e2 = (i < g2->n && j < g2->n) ? g2->mat[i][j] : 0;
            res->mat[i][j] = (e1 || e2) ? 1 : 0;
        }
    }
    return res;
}

Graph* intersectionGraphs(Graph* g1, Graph* g2) {
    int minN = (g1->n < g2->n) ? g1->n : g2->n;
    Graph* res = createGraph(minN);
    for (int i = 0; i < minN; i++) {
        for (int j = 0; j < minN; j++) {
            res->mat[i][j] = (g1->mat[i][j] && g2->mat[i][j]) ? 1 : 0;
        }
    }
    return res;
}

Graph* ringSumGraphs(Graph* g1, Graph* g2) {
    int maxN = (g1->n > g2->n) ? g1->n : g2->n;
    Graph* temp = createGraph(maxN);

    for (int i = 0; i < maxN; i++) {
        for (int j = 0; j < maxN; j++) {
            int e1 = (i < g1->n && j < g1->n) ? g1->mat[i][j] : 0;
            int e2 = (i < g2->n && j < g2->n) ? g2->mat[i][j] : 0;
            temp->mat[i][j] = (e1 ^ e2);
        }
    }

    int* active = (int*)calloc(maxN, sizeof(int));
    int activeCount = 0;
    for (int i = 0; i < maxN; i++) {
        int deg = 0;
        for (int j = 0; j < maxN; j++) {
            if (temp->mat[i][j]) deg++;
        }
        if (deg > 0) {
            active[i] = 1;
            activeCount++;
        }
    }

    Graph* res = createGraph(activeCount);
    int r = 0;
    for (int i = 0; i < maxN; i++) {
        if (!active[i]) continue;
        strcpy(res->labels[r], temp->labels[i]);
        int c = 0;
        for (int j = 0; j < maxN; j++) {
            if (!active[j]) continue;
            res->mat[r][c] = temp->mat[i][j];
            c++;
        }
        r++;
    }

    free(active);
    freeGraph(temp);
    return res;
}

// --- ЗАДАНИЕ 4*: ДЕКАРТОВО ПРОИЗВЕДЕНИЕ ---

Graph* cartesianProductGraphs(Graph* g1, Graph* g2) {
    int totalN = g1->n * g2->n;
    Graph* res = createGraph(totalN);

    for (int i = 0; i < g1->n; i++) {
        for (int k = 0; k < g2->n; k++) {
            int idx = i * g2->n + k;
            sprintf(res->labels[idx], "%d_%d", i + 1, k + 1);
        }
    }

    for (int i = 0; i < g1->n; i++) {
        for (int k = 0; k < g2->n; k++) {
            int row = i * g2->n + k;
            for (int j = 0; j < g1->n; j++) {
                for (int l = 0; l < g2->n; l++) {
                    int col = j * g2->n + l;
                    if ((i == j && g2->mat[k][l]) || (k == l && g1->mat[i][j])) {
                        res->mat[row][col] = 1;
                    }
                    else {
                        res->mat[row][col] = 0;
                    }
                }
            }
        }
    }
    return res;
}

// --- ГЛАВНАЯ ФУНКЦИЯ ---

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int maxN1, maxN2, probVert, probEdge;

    printf("==========================================================\n");
    printf("   ЛАБОРАТОРНАЯ РАБОТА №6: ОПЕРАЦИИ НАД ГРАФАМИ\n");
    printf("==========================================================\n\n");

    printf("Введите макс. количество вершин графа G1 (например, 5): ");
    if (scanf("%d", &maxN1) != 1 || maxN1 < 2) maxN1 = 5;
    printf("Введите макс. количество вершин графа G2 (например, 5): ");
    if (scanf("%d", &maxN2) != 1 || maxN2 < 2) maxN2 = 5;

    printf("Введите вероятность появления вершины (0..100%%, 100 = все вершины): ");
    if (scanf("%d", &probVert) != 1 || probVert < 0 || probVert > 100) probVert = 100;

    printf("Введите вероятность появления ребра (0..100%%): ");
    if (scanf("%d", &probEdge) != 1 || probEdge < 0 || probEdge > 100) probEdge = 50;

    int n1 = generateVertexCount(maxN1, probVert);
    int n2 = generateVertexCount(maxN2, probVert);
    printf("\nСгенерировано вершин -> G1: %d, G2: %d (вероятность ребра: %d%%)\n", n1, n2, probEdge);

    // ================== ЗАДАНИЕ 1 и 1* ==================
    printf("\n==================== ЗАДАНИЕ 1 и 1* ====================\n");
    Graph* G1 = createGraph(n1);
    Graph* G2 = createGraph(n2);
    generateRandomGraph(G1, probEdge);
    generateRandomGraph(G2, probEdge);

    printMatrix(G1, "Граф G1");
    printAdjList(G1, "Граф G1");

    printMatrix(G2, "Граф G2");
    printAdjList(G2, "Граф G2");

    // ================== ЗАДАНИЕ 2 и 2* ==================
    printf("\n==================== ЗАДАНИЕ 2 и 2* ====================\n");
    int u, v;

    // --- 2а: Отождествление вершин (с сохранением петли!) ---
    printf("\n[2а] ОТОЖДЕСТВЛЕНИЕ ВЕРШИН в графе G1 (с петлёй при смежности)\n");
    printf("Введите номера двух различных вершин (от 1 до %d) через пробел: ", G1->n);
    scanf("%d %d", &u, &v);
    if (u < 1 || u > G1->n || v < 1 || v > G1->n || u == v) {
        printf("Некорректный ввод! Выбраны вершины 1 и 2.\n");
        u = 1; v = 2;
    }
    Graph* gIdentMat = identifyMatrix(G1, u - 1, v - 1, 1); // allowLoop = 1
    printMatrix(gIdentMat, "Результат отождествления (матрица, с петлёй)");

    Graph* gIdentList = identifyAdjList(G1, u - 1, v - 1, 1); // allowLoop = 1
    printAdjList(gIdentList, "Результат отождествления (списки, с петлёй)");
    freeGraph(gIdentMat);
    freeGraph(gIdentList);

    // --- 2б: Стягивание ребра (без петли) ---
    printf("\n[2б] СТЯГИВАНИЕ РЕБРА в графе G1 (без петли)\n");
    printf("Введите номера двух СМЕЖНЫХ вершин (от 1 до %d) через пробел: ", G1->n);
    scanf("%d %d", &u, &v);
    if (u < 1 || u > G1->n || v < 1 || v > G1->n || u == v) {
        printf("Некорректные номера вершин!\n");
    }
    else {
        if (G1->mat[u - 1][v - 1] == 0) {
            printf("Между v%d и v%d нет ребра. Добавим его временно для демонстрации стягивания.\n", u, v);
            G1->mat[u - 1][v - 1] = G1->mat[v - 1][u - 1] = 1;
            matrixToAdjList(G1);
        }
        Graph* gContractMat = identifyMatrix(G1, u - 1, v - 1, 0); // allowLoop = 0
        printMatrix(gContractMat, "Результат стягивания ребра (матрица)");

        Graph* gContractList = identifyAdjList(G1, u - 1, v - 1, 0); // allowLoop = 0
        printAdjList(gContractList, "Результат стягивания ребра (списки)");
        freeGraph(gContractMat);
        freeGraph(gContractList);
    }

    // --- 2в: Расщепление / клонирование вершины (рёбра делятся пополам) ---
    printf("\n[2в] РАСЩЕПЛЕНИЕ (КЛОНИРОВАНИЕ) ВЕРШИНЫ в графе G1 (рёбра пополам)\n");
    printf("Введите номер вершины (от 1 до %d): ", G1->n);
    scanf("%d", &u);
    if (u < 1 || u > G1->n) {
        printf("Некорректный номер! Выбрана вершина 1.\n");
        u = 1;
    }
    Graph* gSplitMat = splitMatrix(G1, u - 1);
    printMatrix(gSplitMat, "Результат расщепления вершины (матрица)");

    Graph* gSplitList = splitAdjList(G1, u - 1);
    printAdjList(gSplitList, "Результат расщепления вершины (списки)");
    freeGraph(gSplitMat);
    freeGraph(gSplitList);

    // ================== ЗАДАНИЕ 3 ==================
    printf("\n==================== ЗАДАНИЕ 3 ====================\n");

    Graph* gUnion = unionGraphs(G1, G2);
    printMatrix(gUnion, "[3а] Объединение графов G = G1 U G2");

    Graph* gInter = intersectionGraphs(G1, G2);
    printMatrix(gInter, "[3б] Пересечение графов G = G1 П G2");

    Graph* gRing = ringSumGraphs(G1, G2);
    printMatrix(gRing, "[3в] Кольцевая сумма G = G1 (+) G2 (без изолированных вершин)");

    freeGraph(gUnion);
    freeGraph(gInter);
    freeGraph(gRing);

    // ================== ЗАДАНИЕ 4* ==================
    printf("\n==================== ЗАДАНИЕ 4* ====================\n");
    Graph* gCart = cartesianProductGraphs(G1, G2);
    printMatrix(gCart, "[4*] Декартово произведение G = G1 X G2");
    freeGraph(gCart);

    freeGraph(G1);
    freeGraph(G2);

    printf("\nРабота программы завершена. Нажмите Enter для выхода...\n");
    getchar(); getchar();
    return 0;
}