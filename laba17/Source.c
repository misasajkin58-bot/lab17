// Лабораторная работа 17, вариант эксперимента 1. Сайкин М.С., БТИИ-261
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++)
            if (ptrarr[j] > ptrarr[j + 1]) {
                swap(&ptrarr[j], &ptrarr[j + 1]);
                swapped = 1;
            }
        if (!swapped) break;   // массив уже упорядочен
    }
}

void sort_kokteil(int* ptrarr, int n) {
    int left = 0, right = n - 1, swapped = 1;
    while (left < right&& swapped) {
        swapped = 0;
        for (int j = left; j < right; j++)
            if (ptrarr[j] > ptrarr[j + 1]) {
                swap(&ptrarr[j], &ptrarr[j + 1]);
                swapped = 1;
            }
        right--;
        for (int j = right; j > left; j--)
            if (ptrarr[j] < ptrarr[j - 1]) {
                swap(&ptrarr[j], &ptrarr[j - 1]);
                swapped = 1;
            }
        left++;
    }
}

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++)
            if (ptrarr[j] < ptrarr[imin]) imin = j;
        if (imin != i) swap(&ptrarr[i], &ptrarr[imin]);
    }
}

void sort_insert(int* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        int temp = ptrarr[i], j = i;
        while (j > 0 && ptrarr[j - 1] > temp) {
            ptrarr[j] = ptrarr[j - 1];
            j--;
        }
        ptrarr[j] = temp;
    }
}

// Случайный массив
int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++)
        ptrarr[i] = rand() % 10000;
    return ptrarr;
}

int put_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) printf("%d ", ptrarr[i]);
    printf("\n");
    return size;
}

int* create(int n) {
    int* p = (int*)malloc(n * sizeof(int));
    if (p == NULL) {
        puts("Ошибка выделения памяти");
        exit(1);
    }
    return p;
}

int random_index(int n) {
    return (int)(((unsigned)rand() * 32768u + (unsigned)rand()) % (unsigned)n);
}

// type: 0 случайный, 1 частично, 2 обратный, 3 почти отсортированный
void make_data(int* a, int n, int type) {
    if (type == 0) { full_array(a, n); return; }
    for (int i = 0; i < n; i++)
        a[i] = (type == 2) ? n - i : i;
    if (type == 1) {             // 25 % элементов не на своих местах
        int k = n / 4;
        int* pos = create(n);
        for (int i = 0; i < n; i++) pos[i] = i;
        for (int i = 0; i < k; i++)
            swap(&pos[i], &pos[i + random_index(n - i)]);
        int first = a[pos[0]];
        for (int i = 0; i < k - 1; i++) a[pos[i]] = a[pos[i + 1]];
        a[pos[k - 1]] = first;
        free(pos);
    }
    if (type == 3)               // перемешивание внутри блоков по 6
        for (int s = 0; s < n; s += 6) {
            int len = n - s < 6 ? n - s : 6;
            for (int i = len - 1; i > 0; i--)
                swap(&a[s + i], &a[s + rand() % (i + 1)]);
        }
}

int is_sorted(const int* a, int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

// Среднее время одной сортировки в секундах
double measure(void (*sort)(int*, int), const int* source, int* work, int n, int runs) {
    int count = 0;
    double total = 0;
    clock_t t = clock();
    // не меньше runs запусков и не меньше 0.05 с, так как clock() грубый
    do {
        memcpy(work, source, n * sizeof(int));
        sort(work, n);
        count++;
        total = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    } while (count < runs || total < 0.05);
    if (!is_sorted(work, n)) {
        puts("Ошибка сортировки");
        exit(1);
    }
    return total / count;
}

void (*sorts[4])(int*, int) = { sort_select, sort_bubble, sort_kokteil, sort_insert };
const char* names[4] = { "Выбором", "Пузырьковая", "Коктельная", "Вставками" };
const char* types[4] = { "Случайный", "Частично отсортированный", "Обратный", "Почти отсортированный" };

// Задание 2: ввод размера и замер времени
void demo(void) {
    int size;
    printf("Размер массива (2..20000): ");
    if (scanf("%d", &size) != 1 || size < 2 || size > 20000) {
        puts("Неверный ввод");
        exit(1);
    }
    int* source = full_array(create(size), size);
    int* work = create(size);
    if (size <= 30) put_array(source, size);
    for (int i = 0; i < 4; i++) {
        double time_s = measure(sorts[i], source, work, size, 1);
        printf("%s: %.9f с\n", names[i], time_s);
        if (size <= 30) put_array(work, size);
    }
    free(source);
    free(work);
}

// Задание 3: эксперимент по протоколу, таблица пишется в results.csv
void experiment(void) {
    const int sizes[3] = { 100, 1000, 10000 };
    FILE* out = fopen("results.csv", "w");
    if (out == NULL) {
        puts("Не удалось создать results.csv");
        return;
    }
    fprintf(out, "Алгоритм;Размер;Тип данных;Время (с);Относительно лучшего\n");
    for (int s = 0; s < 3; s++) {
        int n = sizes[s], runs = n == 10000 ? 10 : 50;
        int* source = create(n);
        int* work = create(n);
        for (int type = 0; type < 4; type++) {
            make_data(source, n, type);
            double t[4], best;
            for (int i = 0; i < 4; i++)
                t[i] = measure(sorts[i], source, work, n, runs);
            best = t[0];
            for (int i = 1; i < 4; i++)
                if (t[i] < best) best = t[i];
            printf("\nn = %d, %s\n", n, types[type]);
            for (int i = 0; i < 4; i++) {
                printf("  %.9f с  x%-8.1f %s\n", t[i], t[i] / best, names[i]);
                fprintf(out, "%s;%d;%s;%.9f;%.1f\n", names[i], n, types[type], t[i], t[i] / best);
            }
        }
        free(source);
        free(work);
    }
    fclose(out);
    puts("\nРезультаты сохранены в results.csv");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned)time(NULL));
    demo();
    experiment();
    return 0;
}