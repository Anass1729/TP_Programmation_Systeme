#include <unistd.h>
#include <stdlib.h>

int main(void)
{
    static const char message[] = "Hello ENSEA!\n";
    write(STDOUT_FILENO, message, sizeof(message) - 1);
    return EXIT_SUCCESS;
}
