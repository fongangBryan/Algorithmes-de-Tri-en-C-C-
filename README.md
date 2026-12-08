# Algorithmes de Tri en C / C++

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![GCC](https://img.shields.io/badge/GCC-FF6600?style=for-the-badge&logo=gnu&logoColor=white)
![Matplotlib](https://img.shields.io/badge/Matplotlib-11557C?style=for-the-badge&logo=python&logoColor=white)

## Description

Ce projet implémente, compare et benchmarke cinq algorithmes de tri classiques. Il permet de :

- Tester chaque algorithme via un **menu interactif** (affichage du tableau avant/après, temps d'exécution, vérification automatique du résultat)
- **Mesurer** le temps d'exécution sur des tableaux de tailles variables (100 à 10 000 éléments)
- **Générer automatiquement** des graphiques comparatifs avec Python / Matplotlib

L'objectif est de mettre en évidence, par la mesure, les différences de performance entre les algorithmes en fonction de leur complexité.

Le code est **portable** : il compile sous Linux / macOS (GCC, Clang) et sous Windows (MSVC).

## Algorithmes implémentés

| Algorithme | Type | Récursif | En place |
|------------|------|----------|----------|
| Tri à bulles | Comparaison | Non | Oui |
| Tri par insertion | Comparaison | Non | Oui |
| Tri par sélection | Comparaison | Non | Oui |
| Tri rapide (Quicksort) | Comparaison / Diviser pour régner | Oui | Oui |
| Tri fusion (Mergesort) | Comparaison / Diviser pour régner | Oui | Non |

## Aperçu du menu

```text
         @@@@@@@@@@@@@@ ALGORITHMES DE TRI @@@@@@@@@@@@@@

******************************************************************************
1- TRI-BULLE
2- TRI PAR INSERTION
3- TRI PAR SELECTION
4- TRI RAPIDE
5- TRI FUSION
6- QUITTER
******************************************************************************
         Entrer votre choix: 4
Entrer la taille du tableau: 20

@@@@@@@@@@@@@@@ Tableau AVANT tri @@@@@@@@@@@@@@@
54 92 3 62 38 7 56 36 96 80 21 92 22 61 37 79 67 25 16 84

@@@@@@@@@@@@@@@ Tableau APRES tri @@@@@@@@@@@@@@@
3 7 16 21 22 25 36 37 38 54 56 61 62 67 79 80 84 92 92 96

Temps d'execution: 1 microsecondes (0.000001 s)
Verification: tableau correctement trie
```

Au-delà de 1000 éléments, l'affichage du tableau est omis pour garder la console lisible.

## Complexité algorithmique

| Algorithme | Meilleur cas | Cas moyen | Pire cas | Mémoire | Stable |
|------------|--------------|-----------|----------|---------|--------|
| Tri à bulles | O(n)* | O(n²) | O(n²) | O(1) | Oui |
| Tri par insertion | O(n) | O(n²) | O(n²) | O(1) | Oui |
| Tri par sélection | O(n²) | O(n²) | O(n²) | O(1) | Non |
| Tri rapide | O(n log n) | O(n log n) | O(n²) | O(log n) | Non |
| Tri fusion | O(n log n) | O(n log n) | O(n log n) | O(n) | Oui |

\* Le O(n) du tri à bulles suppose une version avec arrêt anticipé (si aucun échange n'a lieu pendant un passage). La version implémentée ici fait toujours tous les passages, donc O(n²) dans tous les cas.

### Principe de chaque algorithme

- **Tri à bulles** : compare les éléments voisins et les échange s'ils ne sont pas dans le bon ordre. À chaque passage, le plus grand élément « remonte » à la fin.
- **Tri par insertion** : prend un élément non trié et l'insère à sa place dans la partie déjà triée.
- **Tri par sélection** : cherche le plus petit élément de la partie non triée et le place à la fin de la partie triée.
- **Tri rapide** : choisit un pivot (ici le premier élément), partitionne le tableau autour du pivot, puis trie récursivement les deux sous-tableaux.
- **Tri fusion** : divise le tableau en deux moitiés, les trie récursivement, puis les fusionne.

## Avantages et inconvénients

### Tri à bulles

- **Avantages** : très simple à comprendre et à coder, stable, en place.
- **Inconvénients** : très lent sur de grands tableaux, O(n²) en moyenne et dans le pire cas, beaucoup d'échanges.

### Tri par insertion

- **Avantages** : efficace sur les petits tableaux et les tableaux presque triés, stable, en place. C'est le plus rapide des trois tris quadratiques.
- **Inconvénients** : inefficace sur les grands tableaux désordonnés (O(n²)).

### Tri par sélection

- **Avantages** : simple, nombre d'échanges minimal (au plus n − 1), en place, temps indépendant de l'ordre initial.
- **Inconvénients** : toujours O(n²) comparaisons, non stable, ne profite pas d'un tableau partiellement trié.

### Tri rapide

- **Avantages** : très rapide en pratique, en place, bonne localité mémoire.
- **Inconvénients** : pire cas O(n²) si le pivot est mal choisi (par exemple sur un tableau déjà trié avec le premier élément comme pivot), non stable, récursif (risque de dépassement de pile sur de très grands tableaux).

### Tri fusion

- **Avantages** : garantie O(n log n) dans tous les cas, stable, adapté aux grands tableaux et aux listes chaînées.
- **Inconvénients** : nécessite O(n) mémoire supplémentaire. Dans cette implémentation, deux allocations (`malloc`) sont faites à chaque fusion, ce qui le rend plus lent que le tri rapide.

## Comparaison des performances

Mesures réalisées par `benchmark.c` sur des tableaux d'entiers aléatoires (compilé avec optimisations `/O2`). Les valeurs exactes dépendent de la machine, mais les tendances restent les mêmes.

| Taille | Bulles | Insertion | Sélection | Rapide | Fusion |
|-------:|-------:|----------:|----------:|-------:|-------:|
| 100 | 4,6 µs | 2,0 µs | 12,8 µs | 0,6 µs | 9,7 µs |
| 1 000 | 0,48 ms | 0,18 ms | 1,35 ms | 0,013 ms | 0,11 ms |
| 10 000 | 38,7 ms | 14,8 ms | 131,7 ms | 0,49 ms | 1,24 ms |

### Tous les algorithmes

![Tous les algorithmes](graphique_tous.png)

### Tris quadratiques vs tris O(n log n)

![Comparaison](graphique_comparaison.png)

### Échelle logarithmique

![Échelle log](graphique_log.png)

En échelle log-log, une complexité O(n^k) apparaît comme une droite de pente k. On observe clairement que :

- Les tris **à bulles**, **par insertion** et **par sélection** ont une pente d'environ 2 : multiplier la taille par 10 multiplie le temps par ~100 (O(n²)).
- Le **tri rapide** et le **tri fusion** ont une pente proche de 1 (O(n log n)) : à 10 000 éléments, ils sont 30 à 270 fois plus rapides que les tris quadratiques.
- Le **tri rapide** est le plus rapide sur des données aléatoires, environ 2,5 fois plus que le tri fusion (pas d'allocation mémoire).
- Parmi les tris quadratiques, l'**insertion** est la plus rapide : elle s'arrête dès que l'élément est à sa place, alors que la sélection parcourt toujours toute la partie non triée.

### Méthodologie du benchmark

- Le même tableau aléatoire est utilisé pour les cinq algorithmes à une taille donnée (chaque tri travaille sur une copie).
- Chronomètre haute précision : `QueryPerformanceCounter` sous Windows, `clock_gettime(CLOCK_MONOTONIC)` sous Linux.
- Sur les petites tailles, un tri dure moins d'une microseconde : la mesure est **répétée** jusqu'à cumuler au moins 50 ms, puis on prend la moyenne.
- Le résultat de chaque tri est **vérifié** (le programme s'arrête avec une erreur si un tableau n'est pas trié).

## Structure du projet

```text
.
├── combined-work.cpp          # Programme principal (menu interactif)
├── benchmark.c                # Programme de benchmark automatique
├── plot_benchmark.py          # Script Python de génération des graphiques
├── benchmark.csv              # Résultats bruts (généré)
├── graphique_tous.png         # Graphique comparatif (généré)
├── graphique_comparaison.png  # Quadratiques vs O(n log n) (généré)
├── graphique_log.png          # Échelle logarithmique (généré)
└── README.md
```

## Compilation et exécution

### Prérequis

- Un compilateur C/C++ :
  - **Linux / macOS** : GCC (`gcc` / `g++`) ou Clang
  - **Windows** : MSVC (Visual Studio Build Tools), à utiliser depuis le *Developer Command Prompt*
- **Python 3** avec `matplotlib` (`pip install matplotlib`)

### Linux / macOS

```bash
# Programme interactif (fichier C++ : utiliser g++, pas gcc)
g++ -O2 combined-work.cpp -o tri
./tri

# Benchmark puis graphiques
gcc -O2 benchmark.c -o benchmark
./benchmark
python3 plot_benchmark.py
```

### Windows (Developer Command Prompt)

```bat
cl /O2 /EHsc combined-work.cpp /Fe:tri.exe
tri.exe

cl /O2 benchmark.c /Fe:benchmark.exe
benchmark.exe
python plot_benchmark.py
```

## Pistes d'amélioration

- Tri à bulles avec **arrêt anticipé** (O(n) sur un tableau déjà trié).
- Tri rapide avec **pivot aléatoire ou médiane de trois** pour éviter le pire cas O(n²) sur les tableaux déjà triés.
- Tri fusion avec **un seul tampon alloué une fois** au lieu de deux `malloc` par fusion.
- Benchmark sur d'autres types d'entrées : tableau déjà trié, trié à l'envers, beaucoup de doublons.
- Ajout d'autres algorithmes : tri par tas (heapsort), tri Shell, tri par comptage.
