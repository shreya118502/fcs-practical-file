#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t cpid;
    int status = 0;

    printf("Parent Process Started | PID: %d\n", getpid());

    cpid = fork();

    if (cpid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    } else if (cpid == 0) {
        printf("Child Process Running  | PID: %d | Parent PID: %d\n", getpid(), getppid());
        printf("Child executing 'whoami' via execlp()...\n");
        execlp("whoami", "whoami", NULL);
        perror("execlp failed");
        exit(EXIT_FAILURE);
    } else {
        printf("Parent waiting for child (PID: %d) to finish...\n", cpid);
        waitpid(cpid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Child exited cleanly with status: %d\n", WEXITSTATUS(status));
        }
        printf("Parent Process Exiting | PID: %d\n", getpid());
    }

    return EXIT_SUCCESS;
}
