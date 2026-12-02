#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main()
{
    pid_t pid;

    pid = fork();

    if (pid < 0)
    {
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0)
    {
        printf("Child Process:\n");
        printf("Child PID = %d\n", getpid());

        execlp("ls", "ls", NULL);

        printf("Exec failed\n");
    }
    else
    {
        printf("Parent Process:\n");
        printf("Parent PID = %d\n", getpid());

        wait(NULL);

        printf("Child process completed\n");
    }

    return 0;
}
