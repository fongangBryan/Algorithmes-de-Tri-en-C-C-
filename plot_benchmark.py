#!/usr/bin/env python3
"""
Genere des graphiques de comparaison des algorithmes de tri
a partir du fichier benchmark.csv produit par benchmark.c

Usage:
    python plot_benchmark.py        (Windows)
    python3 plot_benchmark.py       (Linux / macOS)
"""

import csv
import sys
from collections import defaultdict
from pathlib import Path

import matplotlib
matplotlib.use("Agg")  # pas besoin d'interface graphique, on ecrit des PNG
import matplotlib.pyplot as plt

DOSSIER = Path(__file__).resolve().parent
CSV = DOSSIER / "benchmark.csv"

STYLES = {
    "bulle":     ("Tri a bulles",      "o-"),
    "insertion": ("Tri par insertion", "s-"),
    "selection": ("Tri par selection", "^-"),
    "rapide":    ("Tri rapide",        "d-"),
    "fusion":    ("Tri fusion",        "*-"),
}


def lire_csv(chemin):
    if not chemin.exists():
        sys.exit(f"Fichier introuvable : {chemin}\nLancez d'abord le programme benchmark.")
    data = defaultdict(lambda: {"x": [], "y": []})
    with open(chemin, newline="") as f:
        for row in csv.DictReader(f):
            algo = row["algo"]
            data[algo]["x"].append(int(row["taille"]))
            data[algo]["y"].append(float(row["temps_us"]) / 1_000_000.0)  # en secondes
    # Trier chaque serie par taille
    for algo in data:
        pairs = sorted(zip(data[algo]["x"], data[algo]["y"]))
        data[algo]["x"] = [p[0] for p in pairs]
        data[algo]["y"] = [p[1] for p in pairs]
    return data


def tracer(data, algos, titre, fichier, log=False):
    plt.figure(figsize=(10, 6))
    for algo in algos:
        if algo not in data:
            continue
        label, style = STYLES[algo]
        x, y = data[algo]["x"], data[algo]["y"]
        if log:  # une echelle log ne supporte pas les valeurs nulles
            x, y = zip(*[(a, b) for a, b in zip(x, y) if b > 0]) or ([], [])
        plt.plot(x, y, style, label=label, linewidth=2)

    if log:
        plt.xscale("log")
        plt.yscale("log")
        plt.xlabel("Nombre d'elements (log)")
        plt.ylabel("Temps en secondes (log)")
        plt.grid(True, which="both", alpha=0.3)
    else:
        plt.xlabel("Nombre d'elements")
        plt.ylabel("Temps (secondes)")
        plt.grid(True, alpha=0.3)

    plt.title(titre, fontsize=14, fontweight="bold")
    plt.legend()
    plt.tight_layout()
    plt.savefig(DOSSIER / fichier, dpi=150)
    plt.close()
    print(f"-> {fichier} genere")


def main():
    data = lire_csv(CSV)

    tracer(data, STYLES, "Temps CPU en fonction de la taille du tableau",
           "graphique_tous.png")
    tracer(data, ["selection", "insertion", "rapide", "fusion"],
           "Tris quadratiques O(n²) vs tris O(n log n)",
           "graphique_comparaison.png")
    tracer(data, STYLES, "Comparaison (echelles logarithmiques)",
           "graphique_log.png", log=True)

    print("\nTermine.")


if __name__ == "__main__":
    main()
