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
#define CLOCK_ERROR "Clock read failed.\n"
#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MAX_ARGS 64
#define NANOSECONDS_PER_SECOND 1000000000L
#define NANOSECONDS_PER_MILLISECOND 1000000L

/* Display the result of the previous command in the shell prompt. */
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

/* Split a command line into arguments separated by spaces or tabs. */
static void parse_command(char *command, char *argv[])
{
    size_t index = 0;
    char *cursor = command;

    while (*cursor != '\0' && index < MAX_ARGS - 1)
    {
        while (*cursor == ' ' || *cursor == '\t')
            cursor++;

        if (*cursor == '\0')
            break;

        argv[index++] = cursor;

        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t')
            cursor++;

        if (*cursor != '\0')
        {
            *cursor = '\0';
            cursor++;
        }
    }

    argv[index] = NULL;
}

/* Compare the command name with the built-in exit command. */
static int is_exit_command(const char *command)
{
    return strncmp(command, EXIT_COMMAND, sizeof(EXIT_COMMAND)) == 0;
}

/* Convert the elapsed time between two clock readings into milliseconds. */
static long calculate_elapsed_ms(const struct timespec *start,
                                 const struct timespec *end)
{
    long elapsed_ns;

    elapsed_ns = (long)(end->tv_sec - start->tv_sec) * NANOSECONDS_PER_SECOND
               + (long)(end->tv_nsec - start->tv_nsec);

    return elapsed_ns / NANOSECONDS_PER_MILLISECOND;
}

/* Start a child process, wait for it and measure its execution time. */
static int execute_command(char *argv[], int *status, long *elapsed_ms)
{
    struct timespec start;
    struct timespec end;
    pid_t pid;
    pid_t waited_pid;
    int timer_started = 1;

    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
    {
        write(STDERR_FILENO, CLOCK_ERROR, sizeof(CLOCK_ERROR) - 1);
        timer_started = 0;
    }

    pid = fork();

    if (pid == 0)
    {
        execvp(argv[0], argv);
        write(STDERR_FILENO, ERROR_MESSAGE, sizeof(ERROR_MESSAGE) - 1);
        _exit(EXIT_FAILURE);
    }

    if (pid < 0)
    {
        write(STDERR_FILENO, FORK_ERROR, sizeof(FORK_ERROR) - 1);
        return 0;
    }

    do
    {
        waited_pid = waitpid(pid, status, 0);
    }
    while (waited_pid == -1 && errno == EINTR);

    if (waited_pid != pid)
    {
        write(STDERR_FILENO, WAIT_ERROR, sizeof(WAIT_ERROR) - 1);
        return 0;
    }

    *elapsed_ms = 0;

    if (timer_started)
    {
        if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
        {
            write(STDERR_FILENO, CLOCK_ERROR, sizeof(CLOCK_ERROR) - 1);
        }
        else
        {
            *elapsed_ms = calculate_elapsed_ms(&start, &end);
        }
    }

    return 1;
}

int main(void)
{
    char command[BUFFER_SIZE];
    char *argv[MAX_ARGS];
    ssize_t bytes_read;
    int status = 0;
    int has_status = 0;
    long elapsed_ms = 0;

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

        if (is_exit_command(argv[0]))
            break;

        has_status = execute_command(argv, &status, &elapsed_ms);
    }

    write(STDOUT_FILENO, GOODBYE_MESSAGE, sizeof(GOODBYE_MESSAGE) - 1);

    return EXIT_SUCCESS;
}
