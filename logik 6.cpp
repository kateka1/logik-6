//унарные и бинарные операции
//унарные - уменьшение или увеличение количесва элементов. стягивание ребра, расщепление вершины, отождествление вершин
//бинарные - объединение, пересечение, кольцевая сумма, декартово произведение


#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

// Структура узла для списка смежности
typedef struct Node {
    int vertex; // Индекс смежной вершины (0 .. n-1)
    struct Node* next;
} Node;

// Структура графа (хранит и матрицу смежности, и списки смежности, и метки вершин)
typedef struct {
    int n;          // Количество вершин
    int** mat;      // Двумерный массив (матрица смежности n x n)
    Node** adj;     // Массив указателей на списки смежности (размера n) (массив списка смежности)
    char** labels;  // Массив строк с именами вершин ("v1", "v2", "v1_v2" и т.д.)
} Graph;

// --- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ПАМЯТИ И ПОСТРОЕНИЯ ---

// Создание пустого графа на n вершин
Graph* createGraph(int n) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->n = n;
    g->mat = (int**)malloc(n * sizeof(int*));
    g->adj = (Node**)malloc(n * sizeof(Node*));
    g->labels = (char**)malloc(n * sizeof(char*));

    for (int i = 0; i < n; i++) {
        g->mat[i] = (int*)calloc(n, sizeof(int)); // calloc сразу заполняет нулями!
        g->adj[i] = NULL;                         // Списки пока пустые
        g->labels[i] = (char*)malloc(32 * sizeof(char));
        sprintf(g->labels[i], "v%d", i + 1);      // Записываем имя "v1", "v2"...
    }
    return g;
}

// Очистка списков смежности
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

// Добавление вершины в конец списка смежности (без дубликатов)
void addEdgeToList(Node** head, int v) {
    Node* curr = *head;
    while (curr) {
        if (curr->vertex == v) return; // Уже есть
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

// Задание 1*: Преобразование матрицы смежности в списки смежности
void matrixToAdjList(Graph* g) {
	clearAdjList(g); // очистим старые списки смежности, если они были
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            if (g->mat[i][j] != 0) {
                addEdgeToList(&g->adj[i], j);
            }
        }
    }
}

// Глубокое копирование графа (чтобы операции не портили исходный граф G1)
Graph* cloneGraph(Graph* src) {
    Graph* dst = createGraph(src->n);
    for (int i = 0; i < src->n; i++) {
        strcpy(dst->labels[i], src->labels[i]);
        for (int j = 0; j < src->n; j++) {
            dst->mat[i][j] = src->mat[i][j];
        }
    }
    matrixToAdjList(dst);
    return dst;
}

// Освобождение памяти графа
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

// Случайная генерация неориентированного графа без петель
void generateRandomGraph(Graph* g) {
    for (int i = 0; i < g->n; i++) {
        g->mat[i][i] = 0; // На главной диагонали 0 (нет петель)
        for (int j = i + 1; j < g->n; j++) {
            int edge = rand() % 2; // Случайное число: 0 или 1
            g->mat[i][j] = edge;
            g->mat[j][i] = edge;   // Граф неориентированный -> матрица симметрична
        }
    }
    matrixToAdjList(g); // Сразу строим по этой матрице списки смежности
}

// Вывод матрицы смежности
void printMatrix(Graph* g, const char* title) {
    printf("\n--- %s (Матрица смежности, вершин: %d) ---\n", title, g->n);
    if (g->n == 0) {
        printf("Граф пуст (нет вершин).\n");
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

// Вывод списков смежности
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

// 2а и 2б: Отождествление вершин u и v (и стягивание ребра) на матрице
// u, v — индексы (0 .. n-1)
Graph* identifyMatrix(Graph* g, int u, int v) { //сразу и для 2a и для 2б, разница лишь в проверке в main на ребро между u и v
    if (u > v) { int t = u; u = v; v = t; }
    Graph* res = createGraph(g->n - 1);

    // Копируем метки и ставим на место u объединённую метку, а v удаляем
    int idx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        if (i == u) {
            sprintf(res->labels[idx], "%s_%s", g->labels[u], g->labels[v]);
        }
        else {
            strcpy(res->labels[idx], g->labels[i]);
        }
        idx++;
    }

    // Формируем новую матрицу: вершина u получает объединение окружений Q = Q1 U Q2
    int r = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        int c = 0;
        for (int j = 0; j < g->n; j++) {
            if (j == v) continue;
            if (i == j) {
                res->mat[r][c] = 0; // // Убираем петлю (если u и v были соединены, ребро исчезает)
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

// 2в: Расщепление вершины u на матрице
Graph* splitMatrix(Graph* g, int u) {
    int newN = g->n + 1;
    Graph* res = createGraph(newN);

    for (int i = 0; i < g->n; i++) {
        strcpy(res->labels[i], g->labels[i]);
    }
    sprintf(res->labels[u], "%s'", g->labels[u]);
    sprintf(res->labels[newN - 1], "%s''", g->labels[u]);

    // Копируем старую матрицу без инцидентных вершине u рёбер
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            if (i != u && j != u) {
                res->mat[i][j] = g->mat[i][j];
            }
        }
    }

    // Распределяем соседей вершины u между u (v') и newN-1 (v'') и соединяем их между собой
    int toggle = 0;
    for (int j = 0; j < g->n; j++) {
        if (j != u && g->mat[u][j]) {
            if (toggle % 2 == 0) {
                res->mat[u][j] = res->mat[j][u] = 1;
            }
            else {
                res->mat[newN - 1][j] = res->mat[j][newN - 1] = 1;
            }
            toggle++;
        }
    }
    // Соединяем расщеплённые части ребром
    res->mat[u][newN - 1] = res->mat[newN - 1][u] = 1;

    return res;
}

// --- ЗАДАНИЕ 2*: УНАРНЫЕ ОПЕРАЦИИ НАПРЯМУЮ НАД СПИСКАМИ СМЕЖНОСТИ ---

// Проверка смежности двух вершин по списку смежности
int areAdjacentInList(Graph* g, int u, int v) {
    Node* curr = g->adj[u];
    while (curr) {
        if (curr->vertex == v) return 1;
        curr = curr->next;
    }
    return 0;
}

// Отождествление вершин u и v напрямую через списки смежности
Graph* identifyAdjList(Graph* g, int u, int v) {
    if (u > v) { int t = u; u = v; v = t; }
    Graph* res = createGraph(g->n - 1);

    // Переносим метки
    int idx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;
        if (i == u) sprintf(res->labels[idx], "%s_%s", g->labels[u], g->labels[v]);
        else strcpy(res->labels[idx], g->labels[i]);
        idx++;
    }

    // Перестраиваем списки смежности: индексы > v сдвигаются на -1, а ссылки на v заменяются на u
    int newIdx = 0;
    for (int i = 0; i < g->n; i++) {
        if (i == v) continue;

        if (i == u) {
            // Объединяем списки смежности вершин u и v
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
                if (target == v) target = u; // Перенаправляем ребро с v на объединённую вершину u
                if (target != i) {
                    int mapped = (target > v) ? target - 1 : target;
                    addEdgeToList(&res->adj[newIdx], mapped);
                }
                curr = curr->next;
            }
        }
        newIdx++;
    }
    return res;
}

// Расщепление вершины u напрямую через списки смежности
Graph* splitAdjList(Graph* g, int u) {
    int newN = g->n + 1;
    int vNew = newN - 1;
    Graph* res = createGraph(newN);

    for (int i = 0; i < g->n; i++) strcpy(res->labels[i], g->labels[i]);
    sprintf(res->labels[u], "%s'", g->labels[u]);
    sprintf(res->labels[vNew], "%s''", g->labels[u]);

    // Копируем списки всех вершин, кроме u (без связей с u, их распределим ниже)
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

    // Распределяем соседей вершины u из её списка смежности между u и vNew
    Node* curr = g->adj[u];
    int toggle = 0;
    while (curr) {
        int neighbor = curr->vertex;
        if (neighbor != u) {
            if (toggle % 2 == 0) {
                addEdgeToList(&res->adj[u], neighbor);
                addEdgeToList(&res->adj[neighbor], u);
            }
            else {
                addEdgeToList(&res->adj[vNew], neighbor);
                addEdgeToList(&res->adj[neighbor], vNew);
            }
            toggle++;
        }
        curr = curr->next;
    }

    // Соединяем u и vNew между собой
    addEdgeToList(&res->adj[u], vNew);
    addEdgeToList(&res->adj[vNew], u);

    return res;
}

// --- ЗАДАНИЕ 3: БИНАРНЫЕ ОПЕРАЦИИ (ОБЪЕДИНЕНИЕ, ПЕРЕСЕЧЕНИЕ, КОЛЬЦЕВАЯ СУММА) ---

// 3а: Объединение G = G1 U G2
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

// 3б: Пересечение G = G1 П G2 (пересечение множеств вершин и рёбер)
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

// 3в: Кольцевая сумма G = G1 (+) G2 (XOR рёбер + удаление изолированных вершин по определению)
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

    // По методичке кольцевая сумма не имеет изолированных вершин — фильтруем их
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

// --- ЗАДАНИЕ 4*: ДЕКАРТОВО ПРОИЗВЕДЕНИЕ G = G1 X G2 ---

Graph* cartesianProductGraphs(Graph* g1, Graph* g2) {
    int totalN = g1->n * g2->n;
    Graph* res = createGraph(totalN);

    // Именуем вершины парами (z_i, v_k)
    for (int i = 0; i < g1->n; i++) {
        for (int k = 0; k < g2->n; k++) {
            int idx = i * g2->n + k;
            sprintf(res->labels[idx], "%d_%d", i + 1, k + 1);
        }
    }

    // (z_i, v_k) и (z_j, v_l) смежны тогда и только тогда, когда:
    // (i == j и v_k смежна с v_l в G2) ИЛИ (k == l и z_i смежна с z_j в G1)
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

    int n1, n2;
    printf("==========================================================\n");
    printf("   ЛАБОРАТОРНАЯ РАБОТА №6: ОПЕРАЦИИ НАД ГРАФАМИ \n");
    printf("==========================================================\n\n");

    printf("Введите количество вершин графа G1 (рекомендуется 4-6): ");
    if (scanf("%d", &n1) != 1 || n1 < 2) n1 = 5;
    printf("Введите количество вершин графа G2 (рекомендуется 4-6): ");
    if (scanf("%d", &n2) != 1 || n2 < 2) n2 = 5;

    // ================== ЗАДАНИЕ 1 и 1* ==================
    printf("\n==================== ЗАДАНИЕ 1 и 1* ====================\n");
    Graph* G1 = createGraph(n1);
    Graph* G2 = createGraph(n2);
    generateRandomGraph(G1);
    generateRandomGraph(G2);

    printMatrix(G1, "Граф G1");
    printAdjList(G1, "Граф G1");

    printMatrix(G2, "Граф G2");
    printAdjList(G2, "Граф G2");

    // ================== ЗАДАНИЕ 2 и 2* ==================
    printf("\n==================== ЗАДАНИЕ 2 и 2* ====================\n");
    printf("(Все унарные операции выполняются над копиями графа G1,\n");
    printf(" чтобы сам G1 оставался неизменным для следующих пунктов)\n");

    int u, v;
    // --- 2а: Отождествление вершин ---
    printf("\n[2а] ОТОЖДЕСТВЛЕНИЕ ВЕРШИН в графе G1\n");
    printf("Введите номера двух различных вершин (от 1 до %d) через пробел: ", G1->n);
    scanf("%d %d", &u, &v);
    if (u < 1 || u > G1->n || v < 1 || v > G1->n || u == v) {
        printf("Некорректный ввод! По умолчанию выбраны вершины 1 и 2.\n");
        u = 1; v = 2;
    }
    Graph* gIdentMat = identifyMatrix(G1, u - 1, v - 1);
    printMatrix(gIdentMat, "Результат отождествления вершин (матрица)");

    Graph* gIdentList = identifyAdjList(G1, u - 1, v - 1);
    printAdjList(gIdentList, "Результат отождествления вершин (списки смежности)");
    freeGraph(gIdentMat);
    freeGraph(gIdentList);

    // --- 2б: Стягивание ребра ---
    printf("\n[2б] СТЯГИВАНИЕ РЕБРА в графе G1\n");
    printf("Введите номера двух СМЕЖНЫХ вершин (от 1 до %d) через пробел: ", G1->n);
    scanf("%d %d", &u, &v);
    if (u < 1 || u > G1->n || v < 1 || v > G1->n || u == v) {
        printf("Некорректные номера вершин!\n");
    }
    else {
        if (G1->mat[u - 1][v - 1] == 0) {
            printf("Внимание: между вершинами v%d и v%d нет ребра в матрице G1!\n", u, v);
            printf("Для демонстрации операции стягивания добавим ребро (v%d, v%d) и стянем его.\n", u, v);
            G1->mat[u - 1][v - 1] = G1->mat[v - 1][u - 1] = 1;
            matrixToAdjList(G1);
        }
        Graph* gContractMat = identifyMatrix(G1, u - 1, v - 1);
        printMatrix(gContractMat, "Результат стягивания ребра (матрица)");

        Graph* gContractList = identifyAdjList(G1, u - 1, v - 1);
        printAdjList(gContractList, "Результат стягивания ребра (списки смежности)");
        freeGraph(gContractMat);
        freeGraph(gContractList);
    }

    // --- 2в: Расщепление вершины ---
    printf("\n[2в] РАСЩЕПЛЕНИЕ ВЕРШИНЫ в графе G1\n");
    printf("Введите номер вершины для расщепления (от 1 до %d): ", G1->n);
    scanf("%d", &u);
    if (u < 1 || u > G1->n) {
        printf("Некорректный номер! По умолчанию выбрана вершина 1.\n");
        u = 1;
    }
    Graph* gSplitMat = splitMatrix(G1, u - 1);
    printMatrix(gSplitMat, "Результат расщепления вершины (матрица)");

    Graph* gSplitList = splitAdjList(G1, u - 1);
    printAdjList(gSplitList, "Результат расщепления вершины (списки смежности)");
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
    printMatrix(gCart, "[4*] Декартово произведение G = G1 X G2 (метки i_k означают пару вершин z_i и v_k)");
    freeGraph(gCart);

    // Очистка исходных графов
    freeGraph(G1);
    freeGraph(G2);

    printf("\nРабота программы завершена. Нажмите Enter для выхода...\n");
    getchar(); getchar();
    return 0;
}