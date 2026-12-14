/* Fichier de configuration pour le jeu Esquive */

/* conditions de compilation */
#ifndef ESQUIVE_CONFIG_H
#define ESQUIVE_CONFIG_H

/* Constantes partagées */
#define ARENE_L        640    // largeur écran
#define ARENE_H        400    // hauteur écran
#define MUR            8      // épaisseur mur
#define TAILLE_JOUEUR  32     // taille joueur agrandie en 2x
#define TAILLE_BALLE   16     // taille balle agrandie en 2x


/* Constantes d'affichage */
#define COULEUR_FOND       200 // vert du terrain
#define COULEUR_LIGNE_TERRAIN 15 // lignes blanches du terrain
#define COULEUR_MUR        15 // couleur des murs
#define PERIODE_AFFICHAGE  16 // temps entre deux images (ms)
#define COULEUR_FIN    28     // couleur du fond de l'écran de fin

/* Constantes des joueurs */
#define PERIODE_JOUEUR     5 // temps entre deux pas de joueur (ms)


/* Constantes de la balle */
#define PAS_BALLE    4
#define PERIODE_BALLE  40
#define PERIODE_BALLE_MIN  6     // vitesse max de la balle
#define ACCELERATION_MS    5000  // accélération de la balle toutes les 5 secondes

#endif
