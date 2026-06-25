#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    pid_t zombie_pid, orphan_pid;

    /* Create Zombie Process */
    zombie_pid = fork();

    if (zombie_pid < 0)
    {
        printf("Fork failed.\n");
        exit(1);
    }

    if (zombie_pid == 0)
    {
        printf("\n[ZOMBIE CHILD] PID = %d\n", getpid());
        printf("[ZOMBIE CHILD] Parent PID = %d\n", getppid());
        printf("[ZOMBIE CHILD] Exiting immediately...\n");
        exit(0);
    }

    /* Create Orphan Process */
    orphan_pid = fork();

    if (orphan_pid < 0)
    {
        printf("Fork failed.\n");
        exit(1);
    }

    if (orphan_pid == 0)
    {
        printf("\n[ORPHAN CHILD] PID = %d\n", getpid());
        printf("[ORPHAN CHILD] Original Parent PID = %d\n", getppid());

        printf("[ORPHAN CHILD] Sleeping for 10 seconds...\n");
        sleep(10);

        printf("\n[ORPHAN CHILD] Woke up.\n");
        printf("[ORPHAN CHILD] New Parent PID = %d\n", getppid());
        printf("[ORPHAN CHILD] I am now an orphan adopted by init/systemd.\n");

        exit(0);
    }

    /* Parent Process */
    printf("\n[PARENT] PID = %d\n", getpid());
    printf("[PARENT] Zombie Child PID = %d\n", zombie_pid);
    printf("[PARENT] Orphan Child PID = %d\n", orphan_pid);

    printf("\n[PARENT] Sleeping for 5 seconds.\n");
    printf("[PARENT] During this time, Zombie Child has terminated ");
    printf("but remains in process table (Zombie).\n");

    sleep(5);

    printf("\n[PARENT] Exiting now.\n");
    printf("[PARENT] Orphan Child is still sleeping and will become an orphan.\n");

    exit(0);
}