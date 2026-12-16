# Q2 — Lecture et exécution d'une commande simple

## Objectif

La deuxième étape transforme l'affichage statique en boucle interactive : le shell lit une commande, l'exécute, attend la fin du programme et réaffiche le prompt.

## Principe

1. `read()` récupère les caractères saisis sur l'entrée standard (`STDIN_FILENO`).
2. Le retour à la ligne est remplacé par `\0` pour obtenir une chaîne C exploitable.
3. `fork()` crée un processus fils. Une valeur négative indique une erreur, zéro correspond au fils et une valeur positive correspond au PID du fils dans le parent.
4. Le fils appelle `execlp()` pour remplacer son programme par la commande demandée. Le `p` de `execlp` permet la recherche dans les répertoires indiqués par `PATH`.
5. Le parent utilise `waitpid()` pour attendre ce fils avant de réafficher le prompt.

Cette étape concerne les commandes simples, sans arguments. Le découpage d'une ligne en plusieurs arguments sera ajouté à la Q6.

## Code

Le fichier autonome de cette étape est [enseash_q2.c](enseash_q2.c).

## Compilation et vérification

```bash
gcc -Wall -Wextra enseash_q2.c -o enseash_q2
./enseash_q2
```

Essais utilisés : `ls`, `pwd`, `date` et `whoami`. Une commande inconnue doit afficher un message d'erreur ; le shell doit ensuite rester disponible.

## Résultat observé

![Essais avec plusieurs commandes simples](Images/commandes.png)

## À retenir

Le trio `fork()`, `exec` et `waitpid()` est au cœur de cette étape. Si le père exécutait directement la commande avec `exec`, le programme du shell serait remplacé et il ne pourrait pas revenir au prompt.
