# TP de programmation système — EnseaSH

**Anass BEZZAZE — ENSEA, 2A**

Ce dépôt présente la réalisation d'un micro-shell en C sous Linux. Le programme `enseash` lit une commande, lance le programme correspondant et affiche des informations sur son exécution.

Le travail est organisé par question pour retrouver facilement l'évolution des fonctionnalités. Le fichier racine `enseash.c` est la version complète actuellement utilisée.

> **Note sur les sources Q1–Q6 :** les fichiers autonomes placés dans les dossiers de questions sont des reconstructions pédagogiques à partir de la version actuelle, de la fiche de compréhension et des fonctionnalités demandées. Ils illustrent l'ajout progressif des mécanismes, mais ne sont pas présentés comme des copies exactes des fichiers historiques qui auraient été sauvegardés à chaque séance.

## Avancement

- **Q1 à Q6 :** fonctionnalités présentes dans la version actuelle et documentées dans ce dépôt.
- **Q7 à Q9 :** non réalisées dans la version présentée ici ; elles ne sont donc pas décrites comme acquises.

## Organisation du dépôt

```text
TP_Programmation_Systeme/
├── Q1/ à Q6/
│   ├── enseash_qN.c
│   ├── README.md
│   └── Images/ ou Captures/
├── enseash.c
├── hello.c
├── signal_test.c
├── Makefile
├── .gitignore
└── LICENSE
```

Les captures déjà présentes sont rangées avec la question correspondante. Les captures Q5 et Q6 ne figuraient pas dans le dépôt initial ; le résultat de test Q5 communiqué pendant la séance est conservé sous forme de trace texte. Les emplacements de captures Q5 et Q6 sont documentés sans image fictive.

## Compilation et lancement

Depuis la racine du dépôt :

```bash
make
./enseash
```

Le Makefile compile le shell et les deux petits programmes de test. Pour ne compiler que le shell manuellement :

```bash
gcc -Wall -Wextra enseash.c -o enseash
./enseash
```

Pour supprimer les exécutables générés :

```bash
make clean
```

Les exécutables (`enseash`, `hello`, `signal_test`) et les fichiers temporaires de l'éditeur ne sont pas suivis par Git.

## Progression du développement

### Q1 — Message d'accueil et prompt

Le programme affiche le message d'accueil et le prompt `enseash %` avec `write()`. À cette étape, le prompt est uniquement affiché : aucune commande n'est encore lue.

Code : [Q1/enseash_q1.c](Q1/enseash_q1.c) · Explications et résultat : [Q1/README.md](Q1/README.md).

![Affichage du message d'accueil et du prompt](Q1/Images/accueil.png)

### Q2 — Lecture et exécution d'une commande simple

La boucle de lecture est introduite avec `read()`. Le shell crée un processus fils avec `fork()` ; le fils remplace son programme avec `execlp()`, tandis que le père attend sa terminaison avec `waitpid()`. Cette séparation permet au shell de rester actif après l'exécution d'une commande.

Code : [Q2/enseash_q2.c](Q2/enseash_q2.c) · Explications et essais : [Q2/README.md](Q2/README.md).

![Essais avec plusieurs commandes simples](Q2/Images/commandes.png)

### Q3 — Sortie du shell

La commande interne `exit` est reconnue avant la création d'un fils. La fin de fichier renvoyée par `read()` (par exemple avec Ctrl+D sur une ligne vide) permet également de sortir de la boucle. Les deux chemins conduisent au même message de sortie.

Code : [Q3/enseash_q3.c](Q3/enseash_q3.c) · Explications et essais : [Q3/README.md](Q3/README.md).

![Sortie avec exit et Ctrl+D](Q3/Images/sortie.png)

### Q4 — Code de retour ou signal

Le père récupère le statut du fils avec `waitpid()`. Les macros `WIFEXITED()` et `WEXITSTATUS()` identifient une terminaison normale et son code de retour. `WIFSIGNALED()` et `WTERMSIG()` identifient une terminaison provoquée par un signal.

Code : [Q4/enseash_q4.c](Q4/enseash_q4.c) · Explications et essais : [Q4/README.md](Q4/README.md).

![Affichage des codes de retour](Q4/Images/statuts.png)

![Test de terminaison par signal](Q4/Images/signal.png)

### Q5 — Mesure du temps d'exécution

La durée écoulée est mesurée avec `clock_gettime()` et l'horloge `CLOCK_MONOTONIC`. La première mesure est faite avant la création du fils et la seconde après que le père a récupéré sa terminaison. Le temps affiché correspond donc au temps écoulé pendant l'exécution et l'attente, pas uniquement au temps CPU consommé.

Code : [Q5/enseash_q5.c](Q5/enseash_q5.c) · Explications et résultat observé : [Q5/README.md](Q5/README.md).

### Q6 — Commandes avec arguments

La ligne saisie est découpée en éléments avec `strtok()`. Le tableau `argv` contient le nom de la commande et ses arguments, puis se termine par un pointeur `NULL`. Le fils utilise `execvp()`, qui reçoit directement ce tableau et recherche le programme dans les répertoires de `PATH`.

Code : [Q6/enseash_q6.c](Q6/enseash_q6.c) · Explications et limites : [Q6/README.md](Q6/README.md).

## Fichiers de test

- `hello.c` affiche un message simple pour vérifier la compilation et l'exécution d'un programme.
- `signal_test.c` déclenche `SIGKILL` afin de vérifier que le shell parent sait afficher une terminaison par signal.

## Limites de la version Q6

Le découpage de la commande repose sur les espaces et les tabulations. Il permet de traiter des commandes avec arguments, mais ne reproduit pas encore toutes les règles d'un shell complet : guillemets, espaces protégés, redirections, tubes (`|`) et exécution en arrière-plan (`&`) ne sont pas implémentés dans cette version.

## Utilisation de l'IA et déroulement du TP

J'ai utilisé un outil d'IA comme aide technique au début du TP pour connecter GitHub au terminal de l'école. Mon dépôt étant privé, j'ai rencontré des difficultés d'authentification. L'IA m'a guidé pour créer et configurer une clé SSH afin de pouvoir cloner le dépôt et travailler depuis le terminal.

Je m'en suis également servi comme aide pédagogique pour revoir certains concepts du cours nécessaires à la programmation du shell, notamment la création des processus, l'exécution d'un programme et la récupération de son statut. Ces explications m'ont aidé à comprendre le fonctionnement du code et à avancer dans son développement.

J'ai réalisé ce TP seul. Avec le temps dont je disposais, j'ai pu avancer jusqu'à la question 6.
