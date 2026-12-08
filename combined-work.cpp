#define _CRT_SECURE_NO_WARNINGS  // MSVC : desactive les avertissements sur scanf

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <chrono>

#ifdef _WIN32
    #define CLEAR_SCREEN "cls"
#else
    #define CLEAR_SCREEN "clear"
#endif

// ===================== UTILITAIRES =====================

// Vide le reste de la ligne saisie. Retourne 0 si la fin d'entree (EOF) est atteinte.
int vider_ligne(void) {
    int c;
    while ((c = getchar()) != '\n')
        if (c == EOF) return 0;
    return 1;
}

// Pause portable : vide la ligne en cours puis attend Entree
void pause_ecran(void) {
    vider_ligne();
    printf("\nAppuyez sur Entree pour continuer...");
    fflush(stdout);
    vider_ligne();
}

void swap(long a[], long left, long right) {
    long temp = a[left];
    a[left] = a[right];
    a[right] = temp;
}

void printarray(long a[], long n) {
    for (long i = 0; i < n; i++)
        printf("%ld ", a[i]);
    printf("\n");
}

// Retourne le temps en microsecondes entre deux instants (portable Windows/Linux)
typedef std::chrono::steady_clock::time_point instant_t;

instant_t maintenant(void) {
    return std::chrono::steady_clock::now();
}

long long elapsed_us(instant_t avant, instant_t apres) {
    return std::chrono::duration_cast<std::chrono::microseconds>(apres - avant).count();
}

// ===================== TRI BULLE =====================

void bubble_sort(long list[], long n) {
    for (long i = 0; i < n - 1; i++) {
        for (long d = 0; d < n - i - 1; d++) {
            if (list[d] > list[d + 1])
                swap(list, d, d + 1);
        }
    }
}

// ===================== TRI INSERTION =====================

void insertion_sort(long list[], long n) {
    for (long i = 1; i <= n - 1; i++) {
        long d = i;
        while (d > 0 && list[d] < list[d - 1]) {
            swap(list, d, d - 1);
            d--;
        }
    }
}

// ===================== TRI SELECTION =====================

void selection_sort(long list[], long n) {
    for (long i = 0; i < n - 1; i++) {
        long position = i;
        for (long d = i + 1; d < n; d++) {
            if (list[position] > list[d])
                position = d;
        }
        if (position != i)
            swap(list, i, position);
    }
}

// ===================== TRI RAPIDE =====================

long partition(long a[], long low, long high) {
    long left = low;
    long right = high;
    long pivot_item = a[low];

    while (left < right) {
        while (left < high && a[left] <= pivot_item) left++;
        while (a[right] > pivot_item) right--;
        if (left < right)
            swap(a, left, right);
    }
    a[low] = a[right];
    a[right] = pivot_item;
    return right;
}

void quicksort(long a[], long low, long high) {
    if (high > low) {
        long pivot = partition(a, low, high);
        quicksort(a, low, pivot - 1);
        quicksort(a, pivot + 1, high);
    }
}

// ===================== TRI FUSION =====================

void merge(long array[], long left, long middle, long right) {
    long n1 = middle - left + 1;
    long n2 = right - middle;

    long *L = (long *)malloc(n1 * sizeof(long));
    long *R = (long *)malloc(n2 * sizeof(long));
    if (!L || !R) {
        fprintf(stderr, "Erreur d'allocation memoire dans merge\n");
        free(L); free(R);
        return;
    }

    for (long i = 0; i < n1; i++) L[i] = array[left + i];
    for (long j = 0; j < n2; j++) R[j] = array[middle + 1 + j];

    long i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) array[k++] = L[i++];
        else              array[k++] = R[j++];
    }
    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(long array[], long left, long right) {
    if (left < right) {
        long middle = left + (right - left) / 2;
        merge_sort(array, left, middle);
        merge_sort(array, middle + 1, right);
        merge(array, left, middle, right);
    }
}

// ===================== GESTION DU TABLEAU =====================

long *creer_tableau(long n) {
    long *array = (long *)malloc(n * sizeof(long));
    if (!array) {
        fprintf(stderr, "Erreur d'allocation memoire pour le tableau\n");
        exit(EXIT_FAILURE);
    }
    for (long c = 0; c < n; c++)
        array[c] = 1 + (rand() % 100);
    return array;
}

// ===================== MENU =====================

void afficher_menu(void) {
    system(CLEAR_SCREEN);
    printf("\t\t @@@@@@@@@@@@@@ ALGORITHMES DE TRI @@@@@@@@@@@@@@\n");
    printf("\n******************************************************************************\n");
    printf("1- TRI-BULLE\n");
    printf("2- TRI PAR INSERTION\n");
    printf("3- TRI PAR SELECTION\n");
    printf("4- TRI RAPIDE\n");
    printf("5- TRI FUSION\n");
    printf("6- QUITTER\n");
    printf("******************************************************************************\n");
    printf("\t\t Entrer votre choix: ");
}

// Verifie que le tableau est trie par ordre croissant
int est_trie(long a[], long n) {
    for (long i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

int main(void) {
    int ch;
    srand((unsigned)time(NULL));

    do {
        afficher_menu();
        int lu = scanf("%d", &ch);
        if (lu == EOF) break;              // fin d'entree : on quitte proprement
        if (lu != 1) {
            if (!vider_ligne()) break;
            ch = 0;
            continue;
        }

        if (ch >= 1 && ch <= 5) {
            long n;
            system(CLEAR_SCREEN);
            printf("Entrer la taille du tableau: ");
            if (scanf("%ld", &n) != 1 || n <= 0) {
                printf("Taille invalide.\n");
                pause_ecran();
                continue;
            }

            long *array = creer_tableau(n);
            instant_t avant, apres;

            printf("\n@@@@@@@@@@@@@@@ Tableau AVANT tri @@@@@@@@@@@@@@@\n");
            if (n <= 1000) printarray(array, n);
            else printf("(Tableau de %ld elements, affichage omis)\n", n);

            avant = maintenant();

            switch (ch) {
                case 1: bubble_sort(array, n);    break;
                case 2: insertion_sort(array, n); break;
                case 3: selection_sort(array, n); break;
                case 4: quicksort(array, 0, n - 1); break;
                case 5: merge_sort(array, 0, n - 1); break;
            }

            apres = maintenant();

            printf("\n@@@@@@@@@@@@@@@ Tableau APRES tri @@@@@@@@@@@@@@@\n");
            if (n <= 1000) printarray(array, n);
            else printf("(Tableau de %ld elements, affichage omis)\n", n);

            long long us = elapsed_us(avant, apres);
            printf("\nTemps d'execution: %lld microsecondes (%.6f s)\n",
                   us, us / 1000000.0);
            printf("Verification: %s\n", est_trie(array, n) ? "tableau correctement trie" : "ERREUR, tableau non trie !");

            free(array);
            pause_ecran();
        } else if (ch == 6) {
            system(CLEAR_SCREEN);
            printf("BONNE JOURNEE A VOUS !!!!!!!\n");
        } else {
            printf("Choix incorrect\n");
            pause_ecran();
        }
    } while (ch != 6);

    return 0;
}