# TP de programmation système — EnseaSH

Anass BEZZAZE MGHARI — 2G2TD3TP6

Le but de ce TP est de réaliser un petit shell en C sous Linux. Il doit lire une commande, lancer le programme correspondant et afficher des informations sur son exécution. Le dépôt présente le travail dans l'ordre des questions de l'énoncé, avec un fichier C par étape dans les dossiers `Q1` à `Q6`.

## Q1 — Message d'accueil et prompt

Pour commencer, j'affiche le message d'accueil puis le prompt `enseash %` avec `write()`. J'utilise `STDOUT_FILENO` pour écrire sur la sortie standard. Le `-1` dans `sizeof(MESSAGE) - 1` permet de ne pas envoyer le caractère nul `\0`, qui termine une chaîne en C.

À cette étape, le prompt est seulement affiché : le programme ne lit pas encore de commande.

Code : [Q1/enseash_q1.c](Q1/enseash_q1.c)

![Affichage du message d'accueil et du prompt](Q1/Images/accueil.png)

## Q2 — Lecture et exécution d'une commande

J'ajoute une boucle pour pouvoir saisir plusieurs commandes. `read()` récupère la ligne entrée au clavier. Ensuite, `fork()` crée un processus fils : celui-ci lance la commande avec `execlp()`, tandis que le père attend sa fin avec `waitpid()`. Le shell peut alors revenir au prompt sans se fermer après chaque commande.

Les premiers essais ont été faits avec des commandes simples comme `ls`, `pwd`, `date` et `whoami`. Une commande inconnue affiche un message d'erreur.

Code : [Q2/enseash_q2.c](Q2/enseash_q2.c)

![Essais avec plusieurs commandes simples](Q2/Images/commandes.png)

## Q3 — Sortie du shell

Je traite la commande `exit` directement dans le shell, avant de créer un processus fils. Cela permet de quitter le shell lui-même. J'ajoute aussi le cas où `read()` renvoie `0`, ce qui correspond à une fin de fichier, par exemple avec Ctrl+D sur une ligne vide.

Dans les deux cas, on sort de la boucle puis le message `Bye bye...` est affiché.

Code : [Q3/enseash_q3.c](Q3/enseash_q3.c)

![Sortie avec exit et Ctrl+D](Q3/Images/sortie.png)

## Q4 — Code de retour ou signal

Je récupère maintenant le statut du processus fils avec `waitpid()`. Les macros `WIFEXITED()` et `WEXITSTATUS()` servent à connaître le code de retour lorsque le programme se termine normalement. Pour une terminaison par signal, j'utilise `WIFSIGNALED()` et `WTERMSIG()`.

J'ai vérifié les deux cas avec `true` et `false`, puis avec le programme `signal_test`, qui déclenche `SIGKILL`. Le shell parent reste actif après l'arrêt du fils.

Code : [Q4/enseash_q4.c](Q4/enseash_q4.c)

![Affichage des codes de retour](Q4/Images/statuts.png)

![Test de terminaison par signal](Q4/Images/signal.png)

## Q5 — Mesure du temps d'exécution

J'ajoute `clock_gettime()` avec l'horloge `CLOCK_MONOTONIC`. Je relève une première valeur avant de lancer la commande, puis une seconde après le retour de `waitpid()`. La différence est convertie en millisecondes et ajoutée au prompt.

Le temps affiché correspond au temps écoulé entre le début du lancement et la récupération du fils par le shell. Ce n'est donc pas uniquement le temps CPU utilisé par le programme.

Code : [Q5/enseash_q5.c](Q5/enseash_q5.c)

Lors des essais communiqués, `ls` a par exemple affiché `exit:0|6ms`, la commande inconnue `azerty` a affiché `exit:1|0ms`, et `signal_test` a affiché `sign:9|2ms`. Ces durées peuvent varier selon les exécutions. La transcription est disponible dans [Q5/essais-terminal.txt](Q5/essais-terminal.txt).

## Q6 — Commandes avec arguments

Jusqu'ici, le shell traitait toute la ligne comme un seul nom de commande. Pour pouvoir lancer une commande avec des arguments, comme `hostname -i`, je découpe la saisie en repérant les espaces et les tabulations. Les éléments sont placés dans le tableau `argv`, qui se termine par un pointeur `NULL`.

Le découpage est réalisé dans une fonction dédiée, `parse_command()`. Le fils utilise ensuite `execvp(argv[0], argv)`. Cette fonction reçoit le nom du programme et son tableau d'arguments. Elle cherche aussi le programme dans les répertoires indiqués par `PATH`.

Ce découpage reste simple : les guillemets, les redirections, les pipes et l'exécution en arrière-plan ne sont pas gérés dans cette version.

Code : [Q6/enseash_q6.c](Q6/enseash_q6.c)

## Fichiers de test

- `hello.c` sert à vérifier la compilation et le lancement d'un petit programme.
- `signal_test.c` déclenche `SIGKILL` pour tester l'affichage du numéro de signal dans le prompt.

## Compilation

Depuis la racine du dépôt, le Makefile permet de compiler les programmes :

```bash
make
./enseash
```

On peut aussi compiler le shell directement :

```bash
gcc -Wall -Wextra enseash.c -o enseash
./enseash
```

Pour supprimer les exécutables générés :

```bash
make clean
```

## Utilisation de l'IA

Pendant ce TP, j'ai utilisé l'IA comme un outil d'aide pour mieux comprendre certaines notions du cours et retrouver plus facilement les commandes et fonctions à utiliser en C sous Linux. Elle m'a notamment aidé à revoir le fonctionnement des processus avec `fork()`, le lancement d'un programme avec `exec()` et l'attente de sa fin avec `waitpid()`. Je m'en suis également servi pour mieux comprendre la récupération du code de retour ou du signal qui termine un processus, la mesure du temps d'exécution et le passage d'arguments à une commande.

J'ai aussi utilisé l'IA au début du TP pour configurer GitHub depuis le terminal de l'école. Mon dépôt était privé au départ, ce qui a compliqué la connexion ; j'ai dû mettre en place une clé SSH pour pouvoir synchroniser mes fichiers. Enfin, elle m'a aidé à organiser et mettre en forme le README, ainsi qu'à relire certains passages du code pour en améliorer la lisibilité, notamment le découpage en fonctions et la gestion des arguments.

J'ai réalisé le TP seul et j'ai avancé jusqu'à la question 6.