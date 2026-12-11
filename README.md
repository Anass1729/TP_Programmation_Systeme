# TP de programmation système - EnseaSH

Anass BEZZAZE - ENSEA 2A

Le TP consiste à programmer un shell en C sous Linux. Au fur et à mesure des questions, je complète le fichier `enseash.c` et je sauvegarde chaque version sur GitHub.

## 1. Affichage d'un message d'accueil et d'un prompt simple

Pour commencer, j'affiche le message d'accueil puis le prompt `enseash %` avec `write()`. Le descripteur utilisé est `STDOUT_FILENO` (1). Le `-1` dans `sizeof(...) - 1` permet de ne pas transmettre le caractère de fin de chaîne `\0`.

À ce stade, le programme se termine juste après l'affichage. Il ne lit pas encore les commandes.

## 2. Exécution de la commande saisie et retour au prompt (REPL)

**a) Lecture de la commande**

Pour pouvoir saisir plusieurs commandes à la suite, je place la lecture avec `read()` dans une boucle. La commande est stockée dans un tableau de caractères. Je retire le retour à la ligne et je termine la chaîne par `\0` pour pouvoir l'utiliser par la suite.

**b) Exécution d'une commande simple**

Le problème avec `execlp()` est qu'en cas de succès, le programme en cours est remplacé par la commande à exécuter. J'utilise donc `fork()` pour créer un processus fils qui s'en charge, sans perdre le shell.

**c) Retour au prompt**

Pendant ce temps, le père attend la fin du fils avec `waitpid()` avant de réafficher le prompt. Je fais les essais avec `ls`, `pwd`, `date` et `whoami`. Même lorsque je saisis une commande inexistante (`azerty`), je peux continuer à utiliser le shell.

## 3. Gestion de la sortie du shell

La commande `exit` est un cas particulier puisqu'il faut arrêter le shell lui-même. Je la détecte avec `strncmp()` avant la création du fils. L'autre possibilité est d'appuyer sur `Ctrl+D` sur une ligne vide : dans ce cas, `read()` renvoie 0.

Le message `Bye bye...` se trouve après la boucle. Les deux méthodes permettent bien de revenir au terminal de départ.

## 4. Affichage du code de retour ou du signal

Jusqu'ici, `waitpid()` me permettait seulement d'attendre le fils. Je lui transmets maintenant l'adresse de `status` pour savoir comment le fils s'est terminé. Les macros `WIFEXITED` et `WEXITSTATUS` servent à récupérer le code de retour en cas de terminaison normale. Pour une terminaison par signal, ce sont `WIFSIGNALED` et `WTERMSIG` que j'utilise. Le prompt est préparé avec `snprintf()` puis affiché avec `write()`.

Avec `true`, j'obtiens `[exit:0]`, et avec `false`, `[exit:1]`. Pour `azerty`, le code affiché est 127, celui que j'ai choisi en cas d'échec de `execlp()`.

Pour le dernier test, je lance `signal_test`, un petit programme qui s'envoie le signal `SIGKILL`. Le shell affiche `[sign:9]`. Je peux ensuite exécuter `ls` normalement, puisque seul le processus fils a été arrêté.
