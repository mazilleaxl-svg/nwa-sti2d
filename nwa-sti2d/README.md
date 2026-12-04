# Fiches STI2D-SIN pour NumWorks N0110

Appli NumWorks (`.nwa`) : fiches de formules et resumes (Maths, Physique-chimie,
Techno commune, SIN, Francais-Philo, Histoire-Geo, Anglais), recherche, et deux
jeux (Block Blast, Echecs a deux joueurs).

## Compiler le .nwa sans rien installer (GitHub)

1. Cree un compte gratuit sur github.com.
2. Clique sur **New repository**, donne un nom (ex : `fiches-numworks`), puis **Create repository**.
3. Clique sur **uploading an existing file** et glisse tout le contenu de ce dossier.
   - Le dossier `.github` est cache sur certains ordinateurs. S'il manque, clique sur
     **Add file > Create new file**, tape `.github/workflows/build.yml` comme nom,
     et colle le contenu du fichier `build.yml`.
4. Clique sur **Commit changes**.
5. Ouvre l'onglet **Actions**. Le travail `build-nwa` se lance tout seul (2 a 3 minutes).
   S'il ne se lance pas : **build-nwa > Run workflow**.
6. Quand il est vert, clique dessus et telecharge l'artefact **app-nwa** (un zip).
   Dezippe-le : tu obtiens `app.nwa`.

## Installer sur la calculatrice

1. Branche la N0110 en USB a l'ordinateur (navigateur Chrome ou Edge).
2. Va sur la page des applications du site NumWorks (my.numworks.com/apps),
   puis envoie `app.nwa`.
3. L'appli « Fiches » apparait sur l'ecran d'accueil de la calculatrice.

## Commandes sur l'ecran

- Fleches : naviguer. **OK** : choisir. **Retour** : revenir en arriere (depuis l'accueil : quitter).
- Recherche : fleches pour choisir une lettre, OK pour l'ecrire, `<` efface,
  `>` ouvre la liste des resultats.
- Block Blast : fleches pour deplacer, OK pour poser. Fleche droite au bord de la grille
  pour choisir une autre piece.
- Echecs : OK pour choisir une piece puis sa case d'arrivee.

## Si la compilation echoue

La premiere compilation peut echouer si les outils NumWorks ont change de nom.
Copie le message d'erreur (onglet Actions, etape rouge) : le `Makefile` est a ajuster
d'apres l'exemple officiel `numworks/epsilon-sample-app-c`.

## Modifier les fiches

Les fiches sont dans `content/*.txt`. Une fiche = `category:`, `title:`, `keywords:`,
une ligne vide, puis le texte (40 caracteres par ligne maximum, sans accents).
Separe les fiches par une ligne `---`. Le test `make test` refuse les accents et les lignes trop longues.
