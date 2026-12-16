#include <unistd.h>
#include <stdlib.h>

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "

int main(void)
{
    write(STDOUT_FILENO, WELCOME_MESSAGE, sizeof(WELCOME_MESSAGE) - 1);
    write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);

    return EXIT_SUCCESS;
}
