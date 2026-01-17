#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        pid_t mypid = getpid();

        if (mypid % 3 == 0) {
            exit(0);
        } else {
            exit(1);
        }
    } 
    else if (pid > 0) {
        int status;

        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);

            if (code == 0) {
                printf("Proces %d zakonczony poprawnie\n", pid);
            } else {
                printf("Awaria procesu %d. Restart...\n", pid);
            }
        }
    } 
    else {
        return 1;
    }

    return 0;
}
