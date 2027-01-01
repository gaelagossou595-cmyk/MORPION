# 🎮 MORPION — Jeu en langage C

Un jeu de morpion développé en langage C dans le cadre d'un projet académique à ECE Paris.

Ce projet propose une expérience de jeu en mode local, avec la possibilité d'affronter un autre joueur ou une intelligence artificielle capable d'anticiper les coups grâce à l'algorithme **Minimax**.

## 📌 Présentation du projet

MORPION est un jeu de stratégie sur une grille de 3 × 3 cases. Deux joueurs s'affrontent à tour de rôle en plaçant leurs symboles (X et O). Le premier à aligner trois symboles horizontalement, verticalement ou en diagonale remporte la partie.

Le projet a été conçu pour mettre en pratique les notions d'algorithmique, de programmation en C et de logique de développement.

## ✨ Fonctionnalités

- **Mode 1 joueur contre 1 joueur :** deux personnes peuvent s'affronter sur le même ordinateur.
- **Mode joueur contre ordinateur :** possibilité d'affronter une intelligence artificielle.
- **Intelligence artificielle Minimax :** anticipation des coups possibles et sélection du meilleur coup selon les situations.
- **Gestion des scores :** suivi des victoires de X, des victoires de O et des matchs nuls.
- **Gestion des entrées utilisateur :** vérification et validation des saisies.
- **Affichage du plateau :** grille de jeu avec coordonnées et affichage coloré dans le terminal.
- **Gestion des parties :** possibilité de relancer une partie ou de revenir au menu principal.

## 🧠 Intelligence artificielle : algorithme Minimax

L'un des éléments principaux de ce projet est l'intégration de l'algorithme **Minimax**.

Cet algorithme permet à l'ordinateur d'explorer les différentes possibilités de jeu afin de choisir un coup stratégique.

Son fonctionnement repose sur deux rôles :

- **MAX :** cherche à maximiser le score pour l'ordinateur.
- **MIN :** cherche à minimiser ce score en représentant les meilleurs choix possibles de l'adversaire.

Le système attribue différentes valeurs aux situations :
- `+10` : victoire de l'ordinateur.
- `-10` : victoire de l'adversaire.
- `0` : match nul.

Grâce à cette approche, l'ordinateur peut anticiper les réponses de l'adversaire et choisir ses coups de manière stratégique.

## 🛠️ Technologies et outils

| Technologie / Outil | Utilisation |
|---|---|
| C | Langage de programmation |
| C23 | Standard du langage |
| CMake | Configuration et compilation |
| CLion | Environnement de développement |
| Git & GitHub | Gestion de versions et collaboration |

## ⚙️ Installation et exécution

### 1. Cloner le dépôt

```bash
git clone https://github.com/gaelagossou595-cmyk/MORPION.git
```

### 2. Accéder au projet

```bash
cd MORPION
```

### 3. Configurer la compilation

```bash
cmake -S . -B build
```

### 4. Compiler le projet

```bash
cmake --build build
```

L'exécutable généré peut ensuite être lancé depuis le dossier de compilation.

## 📚 Notions mises en pratique

Ce projet nous a permis de travailler plusieurs notions fondamentales :

- Variables, conditions et boucles.
- Fonctions et organisation du code.
- Tableaux et manipulation de données.
- Gestion et validation des entrées utilisateur.
- Algorithmes de recherche et de décision.
- Récursivité.
- Introduction à l'intelligence artificielle avec Minimax.
- Travail collaboratif avec Git et GitHub.

## 👥 Équipe de développement

Projet réalisé dans le cadre de notre formation à ECE Paris.

- **Gaël AGOSSOU**
- **Amine BAGHADI**

## 🎯 Objectif pédagogique

Ce projet avait pour objectif de renforcer nos bases en programmation C, de développer notre capacité à résoudre des problèmes algorithmiques et de découvrir l'application d'un algorithme de décision dans un jeu.

---

**MORPION** — Un projet pour apprendre, programmer et explorer les premières applications de l'intelligence artificielle. 🚀
