<div align="center">

# 🎓 C-Lingo

**Apprendre le langage C, façon Duolingo, directement dans le terminal**
*Parcours de leçons · Exercices progressifs · Points · Badges · Sauvegarde de la progression*

![C](https://img.shields.io/badge/Langage-C11-A8B9CC?logo=c&logoColor=white)
![GCC](https://img.shields.io/badge/Compilateur-GCC-orange)
![Code::Blocks](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-5BC0EB)
![Interface](https://img.shields.io/badge/Interface-Console-black)

</div>

---

## 📖 À propos

**C-Lingo** est une application console, écrite entièrement en **C**, qui aide à apprendre... le C. L'apprenant suit un **parcours de 11 leçons**, résout **18 exercices** classés par niveau, gagne des **points**, débloque des **badges** et retrouve sa progression à chaque session.

Le projet a été réalisé pour mettre en pratique les notions fondamentales du langage : structures, tableaux, énumérations, chaînes de caractères, fichiers, modularité (en-têtes `.h` / sources `.c`) et compilation séparée.

---

## ✨ Fonctionnalités

- 📚 **Parcours d'apprentissage** : 11 leçons (introduction, variables, boucles et conditions, fonctions, tableaux, pointeurs, structures, récursivité, tris, matrices, fichiers), chacune avec un contenu, un exemple de code et des exercices liés
- 📝 **18 exercices** répartis en **3 niveaux** (facile, moyen, difficile) et **9 catégories**
- 💻 **Mode pratique** : l'utilisateur saisit son code (terminé par `FIN`) et reçoit un **score de conformité sur 100**, une analyse détaillée et un verdict
- 🔎 **Navigation dans les exercices** : tous, par niveau, par catégorie, ou seulement ceux non réussis
- 🏆 **10 badges** à débloquer et **352 points** à gagner au total
- 📊 **Statistiques** de progression (exercices réussis, score, répartition)
- 💾 **Sauvegarde et chargement** de la progression par utilisateur (fichier texte)
- 🖥️ **Multi-plateforme** : effacement d'écran adapté à Windows (`cls`) et Linux/macOS (`clear`)

---

## 🏗️ Architecture

```mermaid
flowchart TD
    M[main.c<br/>menus · progression · badges · évaluation] --> S[structures.h<br/>Exercice · Lecon · Badge · Etudiant]
    M --> E[exercices.c / .h<br/>banque d'exercices · leçons · badges]
    E --> S
    C[correcteur.c / .h<br/>compilation et exécution via gcc]
    M --> F[(progression_NOM.txt)]
```

### Types de données (`structures.h`)

| Structure | Rôle |
|---|---|
| `Exercice` | id, titre, énoncé, catégorie (`enum`), niveau, points, solution, tests, explication |
| `Lecon` | id, titre, contenu, exemple de code, exercices liés |
| `Badge` | nom, description, état (obtenu ou non) |
| `Etudiant` | nom, score, exercices réussis, badges, leçons complétées |

---

## 📋 Contenu pédagogique

### Les 18 exercices

| # | Exercice | Catégorie | Niveau | Points |
|:-:|---|---|:-:|:-:|
| 1 | Hello World | Fonctions | 1 | 5 |
| 2 | Variables et types | Variables | 1 | 8 |
| 3 | Opérations arithmétiques | Variables | 1 | 10 |
| 4 | Boucle for simple | Boucles | 2 | 12 |
| 5 | Condition if-else | Boucles | 2 | 12 |
| 6 | Fonction simple | Fonctions | 2 | 15 |
| 7 | Tableau et boucle | Boucles | 2 | 15 |
| 8 | Fonction maximum | Fonctions | 2 | 15 |
| 9 | Pointeurs basiques | Pointeurs | 3 | 20 |
| 10 | Structure Étudiant | Structures | 3 | 25 |
| 11 | Récursivité : factorielle | Récursivité | 3 | 25 |
| 12 | Tri à bulles | Tri | 3 | 30 |
| 13 | Pointeurs et tableaux | Pointeurs | 3 | 20 |
| 14 | Structure avec pointeurs | Structures | 3 | 25 |
| 15 | Récursivité : Fibonacci | Récursivité | 3 | 30 |
| 16 | Tri par sélection | Tri | 3 | 30 |
| 17 | Matrice 2x2 | Matrices | 3 | 25 |
| 18 | Manipulation de fichiers | Fichiers | 3 | 30 |

### Les 10 badges

| Badge | Condition |
|---|---|
| 🥇 Premier pas | Premier exercice terminé |
| 🌱 Apprenti C | 5 exercices terminés |
| 🧱 Maître des bases | Tous les exercices de niveau 1 |
| 🎯 Pointeur Pro | 2 exercices de pointeurs |
| 🔁 Récursif Confirmé | Exercice de la factorielle |
| ⭐ Expert C | 100 points au total |
| ⚙️ Maître des fonctions | 3 exercices de fonctions |
| 👑 Roi des structures | 2 exercices de structures |
| 🌀 Gourou des tris | 2 exercices de tri |
| 🏆 Légende C | Tous les exercices réussis |

---

## 📁 Structure du projet

```
C-Lingo/
├── main.c            # point d'entrée, menus, évaluation, badges, sauvegarde
├── exercices.c       # banque d'exercices, leçons et badges
├── exercices.h
├── structures.h      # types et constantes
├── correcteur.c      # compilation et exécution du code utilisateur (gcc)
├── correcteur.h
├── fonctions.c       # tris des exercices par points / difficulté
├── C-Lingo.cbp       # projet Code::Blocks
├── Makefile
└── README.md
```

---

## 🚀 Installation et lancement

### Prérequis
- Un compilateur C : **GCC** (MinGW sur Windows, `build-essential` sur Linux, Xcode Command Line Tools sur macOS)

### Avec `make` (Linux, macOS, Git Bash / MSYS2)

```bash
git clone https://github.com/ichaima/C-Lingo.git
cd C-Lingo
make
./c-lingo
```

### Avec GCC directement (Windows inclus)

```bash
gcc -Wall -std=c11 -o c-lingo main.c exercices.c correcteur.c
./c-lingo        # c-lingo.exe sous Windows
```

### Avec Code::Blocks
Ouvrir `C-Lingo.cbp`, puis *Build and run*.

### Utilisation
1. Choisir **Nouvel utilisateur** et saisir son nom (ou **Charger une progression existante**).
2. Suivre le **Parcours d'apprentissage** ou aller directement aux **Exercices pratiques**.
3. En mode pratique, saisir son code puis taper `FIN` sur une ligne seule pour obtenir l'évaluation.

La progression est enregistrée dans `progression_<nom>.txt` : nom, score, exercices réussis, leçons complétées et badges.

---

## ⚠️ Fonctionnement de l'évaluation et limites

L'évaluation du mode pratique est une **vérification heuristique** : elle ne compile ni n'exécute le code saisi. Elle attribue un score sur 100 selon la présence d'éléments attendus (`#include`, `main()`, `printf`, `return`, accolades, points-virgules, parenthèses) et selon la longueur du code par rapport à la solution de référence. Un score ≥ 70 est jugé « bon », ≥ 40 « moyen ».

Elle indique donc si un code *ressemble* à une solution, pas s'il est *correct*. Le fichier `correcteur.c` contient déjà une fonction de compilation et d'exécution réelles via `gcc` (`tester_code_c`), pas encore branchée sur le mode pratique : c'est la première piste d'amélioration.

---

## 🗺️ Perspectives d'évolution

- [ ] Brancher `tester_code_c` pour **compiler et exécuter** le code de l'utilisateur et comparer les sorties à des jeux de tests
- [ ] Sécuriser les saisies (remplacer `scanf` par `fgets`, vérifier les tailles de tampons)
- [ ] Ajouter des exercices et des leçons, notamment sur l'allocation dynamique et les listes chaînées
- [ ] Couleurs et mise en forme du terminal
- [ ] Tests automatisés et intégration continue (GitHub Actions)
- [ ] Mode multilingue (français / anglais)

---

## 👩‍💻 Auteure

**Chaima Baraket**, projet en langage C, 2026
🔗 [GitHub : @ichaima](https://github.com/ichaima) · [LinkedIn](https://www.linkedin.com/in/chaimabaraket/)

---

<div align="center">

⭐ Si ce projet vous plaît, n'hésitez pas à lui laisser une étoile !

</div>
