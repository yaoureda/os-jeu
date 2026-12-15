# Esquive : Anti-Tennis

## Auteurs

Adrien BUECHER <br>
Ossama EL HADARY <br>
Reda YAOU

## Présentation du jeu

Esquive est un jeu à deux joueurs développé sur le système d'exploitation Sextant. Le but du jeu est d'éviter la balle, qui rebondit sur les murs de l'arène et accélère progressivement au cours de la partie.

Lorsqu'un joueur est touché par la balle, la partie se termine et l'autre joueur est déclaré vainqueur.

## Lancement du jeu

1. Démarrer Docker.
2. Sélectionner **Reopen in Container**.
3. Exécuter les commandes suivantes dans le terminal :

   ```bash
   make clean
   make run_gui
   ```

4. Accéder à [http://localhost:5700/vnc.html](http://localhost:5700/vnc.html) depuis un navigateur.
5. Cliquer sur **Connect**.
6. Appuyer sur la touche **Espace** pour démarrer la partie.

## Commandes du jeu

| Déplacement | Joueur 1 | Joueur 2 |
|-------------|----------|----------|
| Haut        | `Z`      | `O`      |
| Gauche      | `Q`      | `K`      |
| Bas         | `S`      | `L`      |
| Droite      | `D`      | `M`      |

Les joueurs peuvent également se déplacer en diagonale en combinant deux touches de déplacement.

## Redémarrage de la partie

À la fin de la partie, le joueur gagnant est affiché à l'écran.

Appuyer sur la touche **R** pour lancer une nouvelle partie sans avoir à redémarrer le programme.