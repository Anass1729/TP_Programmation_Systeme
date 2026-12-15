# TP de programmation système – EnseaSH

Anass BEZZAZE – ENSEA 2A

Le but du TP est de réaliser un micro-shell en C sous Linux. Le programme `enseash` lit une commande, lance le programme correspondant et affiche des informations sur son exécution. Le fichier `enseash.c` a été complété progressivement, en suivant les questions de l'énoncé.

## 1. Affichage du message d'accueil et du prompt

Pour commencer, j'affiche le message d'accueil puis le prompt `enseash %` avec `write()`. J'utilise `STDOUT_FILENO` pour envoyer le texte vers la sortie standard. Dans `sizeof(WELCOME_MESSAGE) - 1`, le `- 1` retire le caractère nul `\0`, qui sert à terminer la chaîne en C mais ne doit pas être envoyé au terminal.

À cette étape, le programme affiche le prompt puis se termine : la lecture des commandes n'est pas encore implémentée.

![Affichage du message d'accueil et du prompt](images/q1-accueil.png)

## 2. Lecture et exécution d'une commande

J'ajoute ensuite une boucle qui permet au shell de lire plusieurs commandes à la suite. `read()` récupère les caractères saisis et les place dans le tableau `command`. J'ajoute le caractère `\0` à la fin de la chaîne et je retire le retour à la ligne lorsqu'il est présent.

Pour lancer une commande sans arrêter le shell, je sépare le travail en deux processus avec `fork()`. Le fils lance le programme demandé avec une fonction de la famille `exec`, tandis que le père attend sa fin avec `waitpid()`. Le prompt n'est donc réaffiché qu'après la fin de la commande.

Les premières commandes utilisées pour vérifier cette boucle sont `ls`, `pwd`, `date` et `whoami`. Une commande inconnue affiche un message d'erreur, mais ne doit pas fermer le shell.

![Essais avec plusieurs commandes simples](images/q2-commandes.png)

## 3. Sortie du shell

La commande `exit` est traitée directement par le shell, avant l'appel à `fork()`. Dans le code actuel, je compare le premier élément de la commande à `EXIT_COMMAND` avec `strcmp()`. Cela permet de quitter le shell lui-même, et non de lancer un processus fils supplémentaire.

L'autre possibilité est d'appuyer sur `Ctrl+D` lorsque la ligne est vide. Dans ce cas, `read()` renvoie `0`, ce qui indique la fin de l'entrée. Les deux cas sortent de la boucle ; le message `Bye bye...` est ensuite affiché à un seul endroit, après la boucle.

![Sortie avec exit et Ctrl+D](images/q3-sortie.png)

## 4. Affichage du code de retour ou du signal

`waitpid()` reçoit maintenant l'adresse de la variable `status`, dans laquelle il écrit les informations sur la fin du processus fils. Les macros `WIFEXITED()` et `WEXITSTATUS()` permettent de connaître le code de retour d'une terminaison normale. Pour une fin provoquée par un signal, j'utilise `WIFSIGNALED()` et `WTERMSIG()`.

La fonction `display_prompt()` prépare le prompt avec `snprintf()`, puis l'affiche avec `write()`. Le programme auxiliaire `signal_test.c` appelle `raise(SIGKILL)` afin de vérifier le cas d'une terminaison par signal.

Les essais réalisés avec `true` et `false` permettent d'observer respectivement les codes de retour `0` et `1`. Avec `signal_test`, le shell affiche le numéro du signal, puis reste utilisable puisque seul le processus fils a été arrêté.

![Affichage des codes de retour avec true et false](images/q4-statuts.png)

![Test d'une terminaison par signal avec signal_test](images/q4-signal.png)

## 5. Mesure du temps d'exécution

J'ajoute `clock_gettime()` avec l'horloge `CLOCK_MONOTONIC`. Je relève une première valeur juste avant `fork()`, puis une seconde après le retour de `waitpid()`. La différence est convertie en millisecondes et stockée dans `elapsed_ms`.

Le prompt affiche désormais à la fois le code de retour ou le signal et le temps écoulé, par exemple sous la forme `enseash [exit:0|10ms] %`. Cette durée correspond au temps écoulé entre la lecture de l'heure juste avant `fork()` et la récupération du fils avec `waitpid()` ; ce n'est pas une mesure du temps CPU consommé uniquement par le programme.

## 6. Exécution de commandes avec arguments

Pour accepter des commandes comme `hostname -i`, je ne peux plus transmettre toute la ligne comme un seul nom de programme. La fonction `parse_command()` découpe donc la chaîne avec `strtok()`, en utilisant les espaces et les tabulations comme séparateurs. Les éléments obtenus sont placés dans le tableau `argv`, qui se termine par un pointeur `NULL`.

Le fils utilise ensuite `execvp(argv[0], argv)`. Cette fonction reçoit le nom du programme et son tableau d'arguments ; elle recherche également le programme dans les répertoires indiqués par `PATH` lorsque nécessaire.

Ce découpage reste volontairement simple : les guillemets, les espaces protégés, les redirections et les pipes ne sont pas encore interprétés comme dans un shell complet.

## Utilisation de l'IA et déroulement du TP

J'ai utilisé un outil d'IA comme aide technique au début du TP pour connecter GitHub au terminal de l'école. Mon dépôt étant privé, j'ai rencontré des difficultés d'authentification. L'IA m'a guidé pour créer et configurer une clé SSH afin de pouvoir cloner le dépôt et travailler depuis le terminal.

Je m'en suis également servi comme aide pédagogique pour revoir certains concepts du cours nécessaires à la programmation du shell, notamment la création des processus, l'exécution d'un programme et la récupération de son statut. Ces explications m'ont aidé à comprendre le fonctionnement du code et à avancer dans son développement. Enfin, l'IA m'a aidé à relire et à mettre en forme ce README.

J'ai réalisé ce TP seul. Avec le temps dont je disposais, j'ai pu avancer jusqu'à la question 6. Par manque de temps, j'ai oublié d'ajouter au README les captures d'écran des questions 5 et 6. Elles sont toujours sur le PC de l'école et ne figurent donc pas dans ce dépôt.

