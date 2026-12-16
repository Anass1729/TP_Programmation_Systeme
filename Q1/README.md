# Q1 — Affichage du message d'accueil et du prompt

## Objectif

La première étape consiste à afficher le message d'accueil puis un prompt simple :

```text
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'.
enseash %
```

À ce stade, le programme ne lit pas encore les commandes. Il affiche seulement les premiers éléments de l'interface du shell.

## Principe

Le programme utilise `write()`, un appel système qui écrit une suite d'octets dans un descripteur de fichier. Ici, `STDOUT_FILENO` désigne la sortie standard, généralement reliée au terminal.

Les chaînes définies comme constantes se terminent en C par un caractère nul `\0`. L'expression `sizeof(MESSAGE) - 1` permet d'écrire le texte sans envoyer ce caractère de fin.

## Code

Le fichier autonome de cette étape est [enseash_q1.c](enseash_q1.c).

## Compilation et vérification

```bash
gcc -Wall -Wextra enseash_q1.c -o enseash_q1
./enseash_q1
```

Le résultat attendu est le message d'accueil suivi de `enseash %`. Le programme se termine ensuite normalement : le prompt n'est pas encore interactif.

## Résultat observé

![Affichage du message d'accueil et du prompt](Images/accueil.png)

## À retenir

- `STDOUT_FILENO` vaut 1 et désigne la sortie standard.
- `write()` reçoit un descripteur, une adresse mémoire et un nombre d'octets.
- À la Q1, le prompt est un simple affichage ; la lecture sera ajoutée à la Q2.
