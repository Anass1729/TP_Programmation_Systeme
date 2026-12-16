# Q6 — Exécution de commandes avec arguments

## Objectif

Jusqu'à la Q5, le shell traite toute la ligne saisie comme un seul nom de commande. Pour lancer une commande comme `hostname -i`, il faut séparer le nom du programme et ses arguments.

## Principe

La fonction `parse_command()` utilise `strtok()` avec les espaces et les tabulations comme séparateurs. Les éléments sont placés successivement dans le tableau `argv`, puis le dernier élément est `NULL` pour respecter le format attendu par les fonctions `exec`.

Le fils appelle ensuite :

```c
execvp(argv[0], argv);
```

Le premier élément désigne le programme et le tableau contient les arguments. Contrairement à `execlp()`, `execvp()` reçoit directement le tableau `argv`.

## Code

Le fichier autonome de cette étape est [enseash_q6.c](enseash_q6.c). La version complète actuelle est également conservée dans le fichier racine [enseash.c](../enseash.c).

## Compilation et vérification

```bash
gcc -Wall -Wextra enseash_q6.c -o enseash_q6
./enseash_q6
```

Commandes utiles pour vérifier le découpage :
- `hostname -i`
- `ls -l`
- `date`

Le dépôt initial ne contenait pas de capture Q6 ; ces commandes sont indiquées comme essais de vérification et non comme résultats photographiés.

## Limites

Le découpage actuel considère les espaces et les tabulations comme des séparateurs. Il ne gère pas encore les guillemets ou les espaces protégés, les redirections `<` et `>`, les tubes `|` ni l'exécution en arrière-plan `&`. Ces fonctionnalités correspondent aux questions suivantes du sujet.

## À retenir

- `strtok()` découpe la chaîne en tokens et remplace les séparateurs par `\0`.
- `argv[0]` contient le nom du programme.
- Le tableau `argv` doit se terminer par `NULL`.
- `execvp()` reçoit le nom du programme et tous ses arguments.
