# Q5 — Mesure du temps d'exécution

## Objectif

Le prompt doit maintenant afficher, en plus du code de retour ou du signal, le temps écoulé pendant l'exécution de la commande.

Exemples de format attendu :

```text
enseash [exit:0|10ms] %
enseash [sign:9|5ms] %
```

## Principe

Le programme utilise `clock_gettime()` avec `CLOCK_MONOTONIC`. Cette horloge mesure un temps monotone, adapté au calcul d'une durée : elle n'est pas destinée à afficher l'heure civile.

Une première lecture est effectuée juste avant `fork()`. Le parent attend ensuite le fils avec `waitpid()`, puis effectue une seconde lecture. La différence est convertie en millisecondes :

```c
elapsed_ms = (end.tv_sec - start.tv_sec) * 1000L
           + (end.tv_nsec - start.tv_nsec) / 1000000L;
```

Cette mesure correspond au temps écoulé entre le début du lancement et la récupération du fils par le parent. Elle inclut donc notamment le temps d'attente et ne représente pas uniquement le temps CPU consommé par le programme.

## Code

Le fichier autonome de cette étape est [enseash_q5.c](enseash_q5.c).

## Compilation et vérification

```bash
gcc -Wall -Wextra -D_POSIX_C_SOURCE=200809L enseash_q5.c -o enseash_q5
./enseash_q5
```

Les essais effectués avec `ls`, une commande inconnue et `./signal_test` permettent de vérifier respectivement une fin normale, un code d'échec et une terminaison par signal.

## Résultat observé pendant la séance

La trace terminal communiquée montre notamment `ls` avec `exit:0|6ms`, la commande inconnue `azerty` avec `exit:1|0ms`, puis `./signal_test` avec `sign:9|2ms`. Les valeurs en millisecondes peuvent varier d'une exécution à l'autre.

La trace complète est conservée dans [essais-terminal.txt](essais-terminal.txt). La capture d'écran Q5 n'était pas présente dans le dépôt initial ; aucune image n'a été créée pour la remplacer.

## À retenir

- `CLOCK_MONOTONIC` convient au calcul d'une durée.
- `tv_sec` représente les secondes et `tv_nsec` les nanosecondes.
- Le temps affiché est une durée écoulée, pas une mesure du temps processeur.
