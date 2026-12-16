#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <time.h>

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
#define MAX_ARGS 64

/* Display information about the previous command. */
static void display_prompt(int status, int has_status, long elapsed_ms)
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
                          "enseash [exit:%d|%ldms] %% ",
                          WEXITSTATUS(status), elapsed_ms);
    }
    else if (WIFSIGNALED(status))
    {
        length = snprintf(prompt, sizeof(prompt),
                          "enseash [sign:%d|%ldms] %% ",
                          WTERMSIG(status), elapsed_ms);
    }
    else
    {
        write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);
        return;
    }

    if (length > 0 && (size_t)length < sizeof(prompt))
        write(STDOUT_FILENO, prompt, (size_t)length);
}

/* Split the command line into a NULL-terminated argv array. */
static void parse_command(char *command, char *argv[])
{
    int index = 0;
    char *token = strtok(command, " \t");

    while (token != NULL && index < MAX_ARGS - 1)
    {
        argv[index++] = token;
        token = strtok(NULL, " \t");
    }

    argv[index] = NULL;
}

int main(void)
{
    char command[BUFFER_SIZE];
    char *argv[MAX_ARGS];
    ssize_t bytes_read;
    pid_t pid;
    pid_t waited_pid;

    int status = 0;
    int has_status = 0;
    long elapsed_ms = 0;
    struct timespec start;
    struct timespec end;

    write(STDOUT_FILENO, WELCOME_MESSAGE, sizeof(WELCOME_MESSAGE) - 1);

    while (1)
    {
        display_prompt(status, has_status, elapsed_ms);

        bytes_read = read(STDIN_FILENO, command, sizeof(command) - 1);

        if (bytes_read == 0)
            break;

        if (bytes_read < 0)
        {
            if (errno == EINTR)
                continue;

            write(STDERR_FILENO, READ_ERROR, sizeof(READ_ERROR) - 1);
            return EXIT_FAILURE;
        }

        command[bytes_read] = '\0';

        if (command[bytes_read - 1] == '\n')
            command[bytes_read - 1] = '\0';

        parse_command(command, argv);

        if (argv[0] == NULL)
            continue;

        if (strcmp(argv[0], EXIT_COMMAND) == 0)
            break;

        if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
        {
            has_status = 0;
            continue;
        }

        pid = fork();

        if (pid == 0)
        {
            execvp(argv[0], argv);

            write(STDERR_FILENO, ERROR_MESSAGE, sizeof(ERROR_MESSAGE) - 1);
            _exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            do
            {
                waited_pid = waitpid(pid, &status, 0);
            }
            while (waited_pid == -1 && errno == EINTR);

            if (waited_pid == pid)
            {
                if (clock_gettime(CLOCK_MONOTONIC, &end) == 0)
                {
                    elapsed_ms = (end.tv_sec - start.tv_sec) * 1000L
                               + (end.tv_nsec - start.tv_nsec) / 1000000L;
                    has_status = 1;
                }
                else
                {
                    has_status = 0;
                }
            }
            else
            {
                has_status = 0;
                write(STDERR_FILENO, WAIT_ERROR, sizeof(WAIT_ERROR) - 1);
            }
        }
        else
        {
            has_status = 0;
            write(STDERR_FILENO, FORK_ERROR, sizeof(FORK_ERROR) - 1);
        }
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE, sizeof(GOODBYE_MESSAGE) - 1);

    return EXIT_SUCCESS;
}
