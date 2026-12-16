# Q3 — Sortie du shell

## Objectif

L'utilisateur doit pouvoir quitter le shell de deux façons : en tapant `exit` ou en envoyant une fin de fichier avec Ctrl+D sur une ligne vide.

## Principe

- **Commande `exit` :** elle est reconnue dans le processus parent, avant `fork()`. C'est le shell lui-même que l'on veut arrêter, pas un processus fils.
- **Ctrl+D :** dans le mode canonique du terminal, Ctrl+D sur une ligne vide conduit `read()` à renvoyer 0. Cette valeur indique une fin de fichier (EOF) ; ce n'est pas un signal envoyé au processus.
- **Sortie commune :** les deux cas provoquent la sortie de la boucle. Le message `Bye bye...` est écrit une seule fois après la boucle.

Un retour négatif de `read()` correspond à une erreur ; `errno` permet notamment de distinguer une interruption (`EINTR`) qui peut être retentée.

## Code

Le fichier autonome de cette étape est [enseash_q3.c](enseash_q3.c).

## Compilation et vérification

```bash
gcc -Wall -Wextra enseash_q3.c -o enseash_q3
./enseash_q3
```

Tester séparément `exit` puis Ctrl+D. Dans les deux cas, le shell doit afficher `Bye bye...` et rendre la main au terminal qui l'a lancé.

## Résultat observé

![Sortie avec exit et Ctrl+D](Images/sortie.png)

## À retenir

`break` sort de la boucle, tandis que le code placé après la boucle est exécuté ensuite. La commande `exit` est une commande interne du shell, aussi appelée *builtin*.
