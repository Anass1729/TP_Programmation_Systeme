#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define ERROR_MESSAGE "Command not found.\n"
#define FORK_ERROR "Fork failed.\n"
#define READ_ERROR "Read failed.\n"
#define WAIT_ERROR "Wait failed.\n"
#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"
#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64


/* Display information about the previous command */
void display_prompt(int status, int has_status)
{
    char prompt[PROMPT_SIZE];
    int length;

    if (!has_status)
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
        return;
    }

    if (WIFEXITED(status))
    {
        length = snprintf(prompt, sizeof(prompt),
                          "enseash [exit:%d] %% ",
                          WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status))
    {
        length = snprintf(prompt, sizeof(prompt),
                          "enseash [sign:%d] %% ",
                          WTERMSIG(status));
    }
    else
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
        return;
    }

    if (length > 0 && length < PROMPT_SIZE)
        write(STDOUT_FILENO, prompt, length);
}

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t bytes_read;
    pid_t pid;
    pid_t waited_pid;

    int status = 0;
    int has_status = 0;

    write(STDOUT_FILENO, WELCOME_MESSAGE,
          sizeof(WELCOME_MESSAGE) - 1);

    while (1)
    {
        display_prompt(status, has_status);

        bytes_read = read(STDIN_FILENO, command,
                          sizeof(command) - 1);

        if (bytes_read == 0)
            break;

        if (bytes_read < 0)
        {
            if (errno == EINTR)
                continue;

            write(STDERR_FILENO, READ_ERROR,
                  sizeof(READ_ERROR) - 1);
            return EXIT_FAILURE;
        }

        command[bytes_read] = '\0';

        if (command[bytes_read - 1] == '\n')
            command[bytes_read - 1] = '\0';

        if (command[0] == '\0')
            continue;

        if (strncmp(command, EXIT_COMMAND,
                    sizeof(EXIT_COMMAND)) == 0)
            break;

        pid = fork();

        if (pid == 0)
        {
            execlp(command, command, (char *)NULL);

            write(STDERR_FILENO, ERROR_MESSAGE,
                  sizeof(ERROR_MESSAGE) - 1);

            _exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            /* Wait until the child terminates */
            do
            {
                waited_pid = waitpid(pid, &status, 0);
            }
            while (waited_pid == -1 && errno == EINTR);

            if (waited_pid == pid)
                has_status = 1;
            else
            {
                has_status = 0;
                write(STDERR_FILENO, WAIT_ERROR,
                      sizeof(WAIT_ERROR) - 1);
            }
        }
        else
        {
            write(STDERR_FILENO, FORK_ERROR,
                  sizeof(FORK_ERROR) - 1);
        }
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE,
          sizeof(GOODBYE_MESSAGE) - 1);

    return EXIT_SUCCESS;
