#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define ERROR_MESSAGE "Command not found.\n"
#define FORK_ERROR "Fork failed.\n"
#define READ_ERROR "Read failed.\n"
#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"
#define BUFFER_SIZE 1024

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t bytes_read;
    pid_t pid;

    write(STDOUT_FILENO, WELCOME_MESSAGE,
          sizeof(WELCOME_MESSAGE) - 1);

    while (1)
    {
        write(STDOUT_FILENO, PROMPT,
              sizeof(PROMPT) - 1);

        bytes_read = read(STDIN_FILENO, command,
                          sizeof(command) - 1);

        if (bytes_read == 0)
            break;

        if (bytes_read < 0)
        {
            write(STDERR_FILENO, READ_ERROR,
                  sizeof(READ_ERROR) - 1);
            return 1;
        }

        command[bytes_read] = '\0';

        if (command[bytes_read - 1] == '\n')
            command[bytes_read - 1] = '\0';

        if (command[0] == '\0')
            continue;

        /* Handle the built-in exit command */
        if (strncmp(command, EXIT_COMMAND,
                    sizeof(EXIT_COMMAND)) == 0)
            break;

        pid = fork();

        if (pid == 0)
        {
            execlp(command, command, (char *)NULL);

            write(STDERR_FILENO, ERROR_MESSAGE,
                  sizeof(ERROR_MESSAGE) - 1);

            _exit(1);
        }
        else if (pid > 0)
        {
            waitpid(pid, NULL, 0);
        }
        else
        {
            write(STDERR_FILENO, FORK_ERROR,
                  sizeof(FORK_ERROR) - 1);
        }
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE,
          sizeof(GOODBYE_MESSAGE) - 1);

    return 0;
}
