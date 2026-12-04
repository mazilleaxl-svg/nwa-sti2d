# Appli NumWorks « Fiches STI2D-SIN » : design

## Pourquoi
Retrouver très vite une formule ou un résumé de cours de Terminale STI2D (spécialité SIN) depuis la calculatrice. Les jeux sont un bonus pour s'amuser entre deux cours.

## Objectifs
- Recherche instantanée dans toutes les fiches (mot-clé, nom de loi, symbole).
- Affichage clair et épuré, style Apple.
- Fonctionne hors ligne et tient dans la mémoire de la N0110.
- Un fichier `.nwa` produit automatiquement par GitHub Actions.

## Hors périmètre (v1)
Les autres spécialités (ITEC, EE, AC), un cours rédigé en entier, tout ce qui dépasse la mémoire de la calculatrice.

## Ce qui serait un échec
Une appli lente, illisible à l'écran, ou trop lourde pour s'installer.

## Contraintes
- Cible : NumWorks N0110, dernier firmware disponible (dit par l'élève).
- Écran 320x240. Police de la calculatrice : pas d'accents ni de symboles mathématiques, donc texte en ASCII.
- Pas de réseau sur la calculatrice : tout est embarqué.

## Approches considérées
- A. C avec le SDK officiel (EADK), compilé en local : le plus documenté, mais demande d'installer des outils.
- B. Même code en C, compilé par GitHub Actions : un vrai `.nwa`, sans rien installer. **Choisie par l'élève.**
- C. Script Python NumWorks : pas de compilation, mais pas une vraie appli et trop limité pour le style et les échecs.

## Décisions de l'élève
- Approche B.
- Spécialité SIN, avec le tronc commun.
- Jeux : échecs et Block Blast.
- Fiches de résumé et de formules en priorité, puis, s'il reste de la place, résumés rapides des autres matières.

## Mes choix (à corriger si besoin)
- Accueil : barre de recherche et catégories (Maths, Physique-chimie, SIN, Jeux, Autres matières). Fond clair, une couleur d'accent bleue, grosses polices, cartes arrondies.
- Une fiche = une notion : formule en gros, 2 à 4 lignes d'explication. Rédigées par moi depuis le programme officiel ; à relire avec le cours de l'élève.
- Formules en ASCII (`U = R x I`), sans accents.
- Recherche filtrée à chaque lettre, avec navigation par catégories en alternative.
- Block Blast sur grille 8x8 ; échecs à deux joueurs sur la même calculatrice, IA simple seulement s'il reste de la place.
- « Autres matières » : Français/Philosophie, Histoire-Géographie, Anglais, en fiches très courtes et de plus faible priorité.
- Pas d'allocation dynamique ; le contenu est généré depuis des fichiers texte au moment de la compilation.

## Laissé au constructeur
Taille maximale exacte du `.nwa`, icône, limites de la police, détails de l'API EADK à vérifier contre l'exemple officiel.
