# Fiches STI2D-SIN pour NumWorks : plan d'implémentation

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Produire un `.nwa` pour NumWorks N0110 contenant des fiches STI2D-SIN avec recherche, deux jeux (Block Blast, échecs) et des fiches courtes d'autres matières.

**Architecture:** Toute la logique (recherche, Block Blast, échecs) est du C portable sans dépendance, testée sur l'ordinateur avec `gcc`. Une fine couche d'interface (`ui.c`) dessine avec l'API EADK. Le contenu des fiches vit dans des fichiers texte, transformés en C à la compilation. GitHub Actions lance les tests puis compile le `.nwa`.

**Tech Stack:** C11, SDK EADK de NumWorks, `arm-none-eabi-gcc`, `nwlink` (npm), Python 3 (générateur de contenu), GitHub Actions.

**Spec:** `docs/superpowers/specs/2026-12-04-numworks-fiches-sti2d-design.md`

## Global Constraints

- Cible : NumWorks N0110, dernier firmware ; écran 320x240.
- Texte en ASCII uniquement (pas d'accents, pas de symboles mathématiques).
- Pas d'allocation dynamique (`malloc` interdit).
- Style : fond clair, une seule couleur d'accent bleue, grosses polices.
- Touches : flèches = naviguer, OK = choisir, Retour = revenir (depuis l'accueil, quitter l'appli).
- Le `.nwa` doit tenir dans la mémoire de l'appli ; la CI échoue avec un message clair s'il dépasse la limite.
- L'API EADK et la chaîne `nwlink` sont à vérifier contre le dépôt officiel `numworks/epsilon-sample-app-c` (je n'ai pas pu les consulter en écrivant ce plan).

## Review Focus

- Recherche vide ou faite d'espaces seulement : n'affiche aucun résultat, ne plante pas.
- Recherche tapée en majuscules ou avec un mot partiel (`DERIV`) : trouve la fiche « derivee ».
- Fiche dont le texte dépasse l'écran : défilement vertical, rien de coupé.
- Block Blast : une pièce qui sort de la grille est refusée ; plus aucune pièce posable = fin de partie.
- Échecs : roque interdit à travers une case attaquée, prise en passant, promotion, pat annoncé comme nulle.

---

### Task 1: Squelette et chaîne de compilation

**Files:**
- Create: `Makefile`, `.github/workflows/build.yml`, `src/main.c`, `tests/run_tests.sh`

**Interfaces:**
- Produces: `make test` (tests sur l'ordinateur), `make build` (produit `output/app.nwa`), `int main(void)` dans `src/main.c`.

- [ ] **Step 1: Partir de l'exemple officiel `epsilon-sample-app-c`** : en reprendre le `Makefile`, l'icône et le point d'entrée, et vérifier que les noms de fonctions EADK utilisés plus bas existent.
- [ ] **Step 2: Écrire `tests/run_tests.sh`** qui compile chaque `tests/test_*.c` avec `gcc -std=c11 -Wall -Werror` et les exécute ; échoue si l'un échoue.
- [ ] **Step 3: Écrire `.github/workflows/build.yml`** : installer `arm-none-eabi-gcc`, Node, `nwlink` ; lancer `make test` puis `make build` ; vérifier la taille du `.nwa` ; publier `output/app.nwa` comme artefact téléchargeable.
- [ ] **Step 4: Écrire `int main(void)`** qui affiche « Hello » en bleu sur fond clair.
- [ ] **Step 5: Pousser sur GitHub et vérifier** que l'artefact `app.nwa` apparaît (Expected : workflow vert).
- [ ] **Step 6: Commit** `chore: squelette et CI`.

### Task 2: Format du contenu et générateur

**Files:**
- Create: `content/maths.txt` (3 fiches d'essai), `tools/gen_content.py`, `tests/test_gen_content.py`
- Produces (généré) : `src/content_data.c`, `src/content.h`

**Interfaces:**
- Produces : `typedef struct { const char *category; const char *title; const char *keywords; const char *body; } Fiche;` , `extern const Fiche FICHES[]; extern const int FICHES_COUNT;`
- Format d'un fichier : blocs séparés par une ligne `---`, avec les lignes `category:`, `title:`, `keywords:` puis le texte.

- [ ] **Step 1: Test** `test_rejects_non_ascii` (une fiche avec « é » fait échouer le générateur) et `test_rejects_long_line` (ligne de plus de 40 caractères refusée).
- [ ] **Step 2: Lancer et constater l'échec.**
- [ ] **Step 3: Implémenter `gen_content.py`** : lit `content/*.txt`, valide (ASCII, 40 caractères par ligne maximum, titre non vide), écrit `src/content_data.c` et `src/content.h`.
- [ ] **Step 4: Lancer et constater le succès**, puis brancher le générateur dans `make`.
- [ ] **Step 5: Commit** `feat: générateur de contenu`.

### Task 3: Moteur de recherche

**Files:**
- Create: `src/search.c`, `src/search.h`, `tests/test_search.c`

**Interfaces:**
- Consumes: `FICHES`, `FICHES_COUNT`.
- Produces: `int search_query(const char *query, int *out_idx, int max_out);` (renvoie le nombre de résultats, écrit les indices triés par pertinence).

- [ ] **Step 1: Tests** : `empty_query_returns_zero` (chaîne vide et chaîne d'espaces → 0), `case_insensitive` (`"OHM"` trouve la fiche contenant « ohm »), `partial_word` (`"deriv"` trouve « derivee »), `title_ranks_before_body`, `multiple_tokens_all_required`, `respects_max_out`.
- [ ] **Step 2: Lancer et constater l'échec.**
- [ ] **Step 3: Implémenter `search_query`** : découpe en mots, chaque mot doit apparaître comme sous-chaîne (sans tenir compte des majuscules) dans titre, mots-clés ou texte ; score titre 3, mots-clés 2, texte 1 ; tri stable.
- [ ] **Step 4: Lancer et constater le succès.**
- [ ] **Step 5: Commit** `feat: recherche`.

### Task 4: Interface : thème, accueil, fiche, recherche

**Files:**
- Create: `src/ui.c`, `src/ui.h`, `src/screens.c`, `src/screens.h`
- Modify: `src/main.c`

**Interfaces:**
- Consumes: `search_query`, `FICHES`.
- Produces: `void ui_draw_text(const char*, int x, int y, uint16_t color, bool large);`, `void ui_fill_rounded(int x,int y,int w,int h,uint16_t color);`, `typedef enum { KEY_UP, KEY_DOWN, KEY_OK, KEY_BACK, KEY_CHAR, KEY_NONE } UiKey; UiKey ui_poll_key(char *ch_out);`, `void screen_home(void); void screen_fiche(int idx); void screen_search(void);`

- [ ] **Step 1: Test** (sur l'ordinateur) de la fonction de découpage du texte en lignes : `wrap_text("abc def", 4, out)` donne `["abc","def"]`, et un mot plus long que la largeur est coupé.
- [ ] **Step 2: Lancer et constater l'échec**, puis implémenter `wrap_text` dans `src/ui.c`.
- [ ] **Step 3: Écrire l'accueil, l'écran de fiche (défilement vertical) et l'écran de recherche** avec les couleurs et les cartes arrondies du design.
- [ ] **Step 4: Compiler via GitHub et tester sur la calculatrice** : la recherche filtre à chaque lettre, Retour revient en arrière (Expected : aucune fiche coupée à l'écran).
- [ ] **Step 5: Commit** `feat: écrans principaux`.

### Task 5: Fiches du tronc commun

**Files:**
- Create: `content/maths.txt`, `content/physique_chimie.txt`, `content/etc.txt`

- [ ] **Step 1:** Écrire les fiches de Terminale STI2D (maths : dérivées, primitives, exponentielle, logarithme, équations différentielles, nombres complexes, probabilités ; physique-chimie : énergie, puissance, électricité, thermique ; enseignement technologique commun), une notion par fiche.
- [ ] **Step 2:** Lancer `make` (Expected : le générateur accepte tout, sans ligne trop longue ni caractère non ASCII).
- [ ] **Step 3:** Faire relire par l'élève avec son cours ; corriger.
- [ ] **Step 4: Commit** `content: tronc commun`.

### Task 6: Fiches SIN

**Files:**
- Create: `content/sin.txt`

- [ ] **Step 1:** Fiches SIN : numération (binaire, hexadécimal), logique, algorithmes, communication, microcontrôleurs, capteurs.
- [ ] **Step 2:** Lancer `make`, relecture par l'élève.
- [ ] **Step 3: Commit** `content: SIN`.

### Task 7: Logique de Block Blast

**Files:**
- Create: `src/blockblast.c`, `src/blockblast.h`, `tests/test_blockblast.c`

**Interfaces:**
- Produces: `typedef struct { uint8_t cells[8][8]; int score; } BBState;`, `void bb_init(BBState*, uint32_t seed);`, `int bb_place(BBState*, int piece, int row, int col);` (renvoie le nombre de lignes et colonnes effacées, ou -1 si refusé), `bool bb_game_over(const BBState*, const int pieces[3]);`, `int bb_piece_count(void);`

- [ ] **Step 1: Tests** : `place_outside_grid_rejected`, `place_on_occupied_rejected`, `full_row_is_cleared_and_scores`, `full_column_is_cleared`, `game_over_when_no_piece_fits`.
- [ ] **Step 2: Lancer et constater l'échec.**
- [ ] **Step 3: Implémenter** les fonctions ci-dessus.
- [ ] **Step 4: Lancer et constater le succès.**
- [ ] **Step 5: Commit** `feat: logique Block Blast`.

### Task 8: Interface de Block Blast

**Files:**
- Create: `src/game_blockblast.c`, `src/game_blockblast.h`
- Modify: `src/screens.c` (entrée « Jeux »)

**Interfaces:**
- Consumes: `bb_*`, `ui_*`.
- Produces: `void game_blockblast_run(void);`

- [ ] **Step 1:** Dessiner la grille 8x8 et les trois pièces à poser ; flèches pour déplacer, OK pour poser, Retour pour quitter.
- [ ] **Step 2:** Compiler via GitHub et tester sur la calculatrice (Expected : une partie complète jouable, écran de fin avec le score).
- [ ] **Step 3: Commit** `feat: Block Blast`.

### Task 9: Logique des échecs

**Files:**
- Create: `src/chess.c`, `src/chess.h`, `tests/test_chess.c`

**Interfaces:**
- Produces: `typedef struct { int8_t board[64]; uint8_t flags; int8_t ep; uint8_t side; } ChessState;`, `typedef struct { uint8_t from, to, promo; } Move;`, `void chess_init(ChessState*);`, `int chess_legal_moves(const ChessState*, Move *out);` , `bool chess_apply(ChessState*, Move);`, `typedef enum { CH_PLAY, CH_CHECK, CH_MATE, CH_STALEMATE } ChessStatus; ChessStatus chess_status(const ChessState*);`, `long chess_perft(const ChessState*, int depth);`

- [ ] **Step 1: Tests de référence** : position de départ, `perft(1)=20`, `perft(2)=400`, `perft(3)=8902` ; position « Kiwipete » (`r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq -`) : `perft(1)=48`, `perft(2)=2039` ; mat du berger détecté (`CH_MATE`) ; un pat connu détecté (`CH_STALEMATE`).
- [ ] **Step 2: Lancer et constater l'échec.**
- [ ] **Step 3: Implémenter** génération des coups légaux (roque, prise en passant, promotion) et détection d'échec.
- [ ] **Step 4: Lancer et constater le succès** (tous les perft exacts).
- [ ] **Step 5: Commit** `feat: logique des échecs`.

### Task 10: Interface des échecs

**Files:**
- Create: `src/game_chess.c`, `src/game_chess.h`
- Modify: `src/screens.c`

**Interfaces:**
- Produces: `void game_chess_run(void);`

- [ ] **Step 1:** Échiquier avec pièces en lettres (`K Q R B N P`, minuscules pour les noirs), curseur à flèches, OK pour sélectionner puis jouer, message « Echec » / « Mat » / « Nulle ».
- [ ] **Step 2:** Compiler via GitHub et tester sur la calculatrice (Expected : une partie à deux jusqu'au mat).
- [ ] **Step 3: Commit** `feat: échecs deux joueurs`.

### Task 11: Autres matières et contrôle de taille

**Files:**
- Create: `content/francais_philo.txt`, `content/histoire_geo.txt`, `content/anglais.txt`
- Modify: `.github/workflows/build.yml` (message de taille)

- [ ] **Step 1:** Fiches très courtes (méthodes et repères principaux).
- [ ] **Step 2:** Lancer la CI : si le `.nwa` dépasse la limite, réduire d'abord ces fiches, puis les moins utiles du tronc commun (Expected : CI verte avec la taille affichée).
- [ ] **Step 3: Commit** `content: autres matières`.

### Task 12: Guide de compilation en français

**Files:**
- Create: `README.md`

- [ ] **Step 1:** Écrire pas à pas : créer un compte GitHub, créer un dépôt, déposer les fichiers, ouvrir l'onglet Actions, télécharger `app.nwa`, l'installer sur la N0110 depuis le site officiel NumWorks. Vérifier les étapes d'installation contre la page officielle à jour.
- [ ] **Step 2: Commit** `docs: guide de compilation`.

---

## Auto-relecture

- Couverture du design : recherche (T3, T4), fiches (T5, T6, T11), jeux (T7 à T10), `.nwa` par GitHub (T1, T11), guide (T12).
- Cohérence des noms : `search_query`, `bb_place`, `chess_legal_moves`, `FICHES` sont utilisés partout de la même façon.
- Proportion : le plan donne des signatures et des tests, pas le code des corps de fonctions.
