#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define COMMAND_ERROR "Command not found.\n"
#define FORK_ERROR "Fork failed.\n"
#define READ_ERROR "Read failed.\n"
#define WAIT_ERROR "Wait failed.\n"
#define GOODBYE_MESSAGE "Bye bye...\n"
#define EXIT_COMMAND "exit"
#define BUFFER_SIZE 1024

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t bytes_read;
    pid_t pid;
    pid_t waited_pid;

    write(STDOUT_FILENO, WELCOME_MESSAGE, sizeof(WELCOME_MESSAGE) - 1);

    while (1)
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);

        bytes_read = read(STDIN_FILENO, command, sizeof(command) - 1);

        if (bytes_read == 0)
            break;

        if (bytes_read < 0)
        {
            if (errno == EINTR)
                continue;

            write(STDERR_FILENO, READ_ERROR, sizeof(READ_ERROR) - 1);
            break;
        }

        command[bytes_read] = '\0';

        if (command[bytes_read - 1] == '\n')
            command[bytes_read - 1] = '\0';

        if (command[0] == '\0')
            continue;

        if (strncmp(command, EXIT_COMMAND, sizeof(EXIT_COMMAND)) == 0)
            break;

        pid = fork();

        if (pid == 0)
        {
            execlp(command, command, (char *)NULL);

            write(STDERR_FILENO, COMMAND_ERROR, sizeof(COMMAND_ERROR) - 1);
            _exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            do
            {
                waited_pid = waitpid(pid, NULL, 0);
            }
            while (waited_pid == -1 && errno == EINTR);

            if (waited_pid == -1)
                write(STDERR_FILENO, WAIT_ERROR, sizeof(WAIT_ERROR) - 1);
        }
        else
        {
            write(STDERR_FILENO, FORK_ERROR, sizeof(FORK_ERROR) - 1);
        }
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE, sizeof(GOODBYE_MESSAGE) - 1);

    return EXIT_SUCCESS;
}
