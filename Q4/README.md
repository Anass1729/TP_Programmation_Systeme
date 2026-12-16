# Q4 — Affichage du code de retour ou du signal

## Objectif

Après chaque commande, le prompt doit indiquer comment le processus fils s'est terminé : normalement avec un code de retour, ou à la suite d'un signal.

## Principe

Le parent passe l'adresse de `status` à `waitpid()`. Le noyau renseigne cette variable avec un statut encodé ; ce n'est pas directement le code de retour du programme.

- `WIFEXITED(status)` vérifie une terminaison normale.
- `WEXITSTATUS(status)` récupère le code de retour lorsque la terminaison est normale.
- `WIFSIGNALED(status)` vérifie une terminaison provoquée par un signal.
- `WTERMSIG(status)` récupère le numéro du signal.

La fonction `display_prompt()` prépare le texte avec `snprintf()`, puis l'envoie au terminal avec `write()`. Le drapeau `has_status` permet de conserver le prompt simple avant la première commande.

## Code

Le fichier autonome de cette étape est [enseash_q4.c](enseash_q4.c).

## Compilation et vérification

Depuis le dossier `Q4` :

```bash
gcc -Wall -Wextra enseash_q4.c -o enseash_q4
gcc -Wall -Wextra ../signal_test.c -o signal_test
./enseash_q4
```

Essais :
- `true` doit conduire à `[exit:0]`.
- `false` doit conduire à `[exit:1]`.
- `./signal_test` doit conduire à `[sign:9]` puisque le programme de test déclenche `SIGKILL`.
- Une commande inconnue affiche une erreur ; dans cette implémentation, le fils se termine avec `EXIT_FAILURE`.

## Résultats observés

![Affichage des codes de retour](Images/statuts.png)

![Test de terminaison par signal](Images/signal.png)

## À retenir

Le père récupère le statut du fils ; le signal de test arrête uniquement le fils. Le shell parent reste actif et peut afficher le prompt suivant.
