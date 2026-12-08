/*
 * Benchmark automatique des algorithmes de tri.
 * Ecrit les resultats dans benchmark.csv (algo,taille,temps_us).
 *
 * Compilation :
 *   Linux/macOS : gcc -O2 benchmark.c -o benchmark
 *   Windows     : cl /O2 benchmark.c /Fe:benchmark.exe
 */
#define _POSIX_C_SOURCE 199309L   /* clock_gettime sous Linux */
#define _CRT_SECURE_NO_WARNINGS   /* fopen sous MSVC */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ===================== CHRONOMETRE PORTABLE ===================== */

#ifdef _WIN32
#include <windows.h>
static double now_us(void) {
    static LARGE_INTEGER freq;
    LARGE_INTEGER c;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1e6 / (double)freq.QuadPart;
}
#else
static double now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e6 + ts.tv_nsec / 1e3;
}
#endif

/* ===================== ALGORITHMES ===================== */

static void swap(long a[], long i, long j) {
    long t = a[i]; a[i] = a[j]; a[j] = t;
}

static void bubble_sort(long l[], long n) {
    for (long i = 0; i < n - 1; i++)
        for (long d = 0; d < n - i - 1; d++)
            if (l[d] > l[d + 1]) swap(l, d, d + 1);
}

static void insertion_sort(long l[], long n) {
    for (long i = 1; i < n; i++) {
        long d = i;
        while (d > 0 && l[d] < l[d - 1]) { swap(l, d, d - 1); d--; }
    }
}

static void selection_sort(long l[], long n) {
    for (long i = 0; i < n - 1; i++) {
        long p = i;
        for (long d = i + 1; d < n; d++)
            if (l[p] > l[d]) p = d;
        if (p != i) swap(l, i, p);
    }
}

static long partition(long a[], long low, long high) {
    long left = low, right = high, pivot = a[low];
    while (left < right) {
        while (left < high && a[left] <= pivot) left++;
        while (a[right] > pivot) right--;
        if (left < right) swap(a, left, right);
    }
    a[low] = a[right]; a[right] = pivot;
    return right;
}
static void quicksort(long a[], long low, long high) {
    if (high > low) {
        long p = partition(a, low, high);
        quicksort(a, low, p - 1);
        quicksort(a, p + 1, high);
    }
}

static void merge(long a[], long l, long m, long r) {
    long n1 = m - l + 1, n2 = r - m;
    long *L = malloc(n1 * sizeof(long)), *R = malloc(n2 * sizeof(long));
    if (!L || !R) { fprintf(stderr, "Erreur d'allocation dans merge\n"); exit(EXIT_FAILURE); }
    for (long i = 0; i < n1; i++) L[i] = a[l + i];
    for (long j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    long i = 0, j = 0, k = l;
    while (i < n1 && j < n2) a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    free(L); free(R);
}
static void merge_sort(long a[], long l, long r) {
    if (l < r) {
        long m = l + (r - l) / 2;
        merge_sort(a, l, m);
        merge_sort(a, m + 1, r);
        merge(a, l, m, r);
    }
}

/* Adaptateurs pour avoir la meme signature (tableau, taille) partout */
static void quick_wrap(long a[], long n) { quicksort(a, 0, n - 1); }
static void merge_wrap(long a[], long n) { merge_sort(a, 0, n - 1); }

/* ===================== MESURE ===================== */

typedef void (*sort_fn)(long[], long);

typedef struct {
    const char *nom;    /* nom ecrit dans le CSV */
    sort_fn     tri;
    long        n_max;  /* taille max testee (les tris O(n^2) sont limites) */
} algo_t;

static void *xmalloc(size_t taille) {
    void *p = malloc(taille);
    if (!p) { fprintf(stderr, "Erreur d'allocation memoire\n"); exit(EXIT_FAILURE); }
    return p;
}

static int est_trie(const long a[], long n) {
    for (long i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

/*
 * Mesure le temps moyen (en microsecondes) d'un tri sur une copie de `base`.
 * Sur les petites tailles un seul tri dure moins d'une microseconde : on repete
 * donc la mesure jusqu'a cumuler au moins TEMPS_MIN_US pour obtenir une moyenne fiable.
 * La copie du tableau n'est pas comptee dans le temps.
 */
#define TEMPS_MIN_US 50000.0
#define REPET_MAX    10000

static double mesurer(const algo_t *algo, const long *base, long *travail, long n) {
    double total = 0.0;
    int repet = 0;
    do {
        memcpy(travail, base, n * sizeof(long));
        double t0 = now_us();
        algo->tri(travail, n);
        total += now_us() - t0;
        repet++;
        if (repet == 1 && !est_trie(travail, n)) {
            fprintf(stderr, "ERREUR : %s n'a pas trie correctement (n=%ld)\n", algo->nom, n);
            exit(EXIT_FAILURE);
        }
    } while (total < TEMPS_MIN_US && repet < REPET_MAX);
    return total / repet;
}

/* rand() est limite a 32767 sous Windows : on combine deux appels */
static long alea(void) {
    return ((long)rand() << 15) ^ rand();
}

int main(void) {
    const long sizes[] = {100, 200, 300, 400, 500, 600, 700, 800, 900, 1000,
                          1500, 2000, 3000, 5000, 7500, 10000};
    const int nsizes = sizeof(sizes) / sizeof(sizes[0]);

    const algo_t algos[] = {
        {"bulle",     bubble_sort,    10000},
        {"insertion", insertion_sort, 10000},
        {"selection", selection_sort, 10000},
        {"rapide",    quick_wrap,     10000},
        {"fusion",    merge_wrap,     10000},
    };
    const int nalgos = sizeof(algos) / sizeof(algos[0]);

    FILE *f = fopen("benchmark.csv", "w");
    if (!f) { perror("fopen"); return 1; }
    fprintf(f, "algo,taille,temps_us\n");

    srand((unsigned)time(NULL));

    printf("%-8s", "taille");
    for (int a = 0; a < nalgos; a++) printf("%14s", algos[a].nom);
    printf("   (temps moyen en microsecondes)\n");

    for (int s = 0; s < nsizes; s++) {
        long n = sizes[s];
        long *base    = xmalloc(n * sizeof(long));
        long *travail = xmalloc(n * sizeof(long));
        for (long i = 0; i < n; i++) base[i] = alea() % 1000000;

        printf("%-8ld", n);
        for (int a = 0; a < nalgos; a++) {
            if (n > algos[a].n_max) { printf("%14s", "-"); continue; }
            double t = mesurer(&algos[a], base, travail, n);
            fprintf(f, "%s,%ld,%.3f\n", algos[a].nom, n, t);
            printf("%14.1f", t);
            fflush(stdout);
        }
        printf("\n");

        free(base);
        free(travail);
    }

    fclose(f);
    printf("\nResultats ecrits dans benchmark.csv\n");
    return 0;
}
