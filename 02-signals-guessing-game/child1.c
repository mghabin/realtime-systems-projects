// Mohammad Ghabin - 1161318
// Ahmad Amer
// Emad Khateeb

#include "local.h"

int main()
{
    int i;
    printf("I am the child  => My PID = %d\n", getpid());
    //code of child here
    //child sensitive to signal USR1
    if (sigset(SIGUSR1, signal_catcher_C1) == SIG_ERR)
    {
        perror("Sigset can not set SIGUSR1");
        exit(SIGUSR1);
    }
    //child sensitive to signal SIGQUIT
    if (sigset(SIGQUIT, signal_catcher_kill) == SIG_ERR)
    {
        perror("Sigset can not set SIGQUIT");
        exit(SIGQUIT);
    }
    //keep child proccess running and waiting for a SIGUSR1 signal
    for (i = 0;; i++)
    {
        // printf("\n.1.%d\n", stat);
        // if (stat)
        // {
        //     printf("\nI am the child [%d], My daddy killed me\n", getpid());
        //     exit(0);
        // }
        //printf("%d\n", killCounter);
        //kill child process after 300 second
        if (killCounter++ < 300)
            sleep(1);
        else
            exit(9);
        ;
    }

    return (0);
}

//For child 1
//This function is to catch the SIGUSR1 signal which sent to first child
void signal_catcher_C1(int the_sig)
{
    printf("\nThe child [%d] has received signal %d\n", getpid(), the_sig);
    //open file p1.txt for writing
    fp1 = fopen("p1.txt", "w");
    //generate random number [1..100]
    random1 = genrateRandom();
    //printf("random 1 = %d\n", random1);
    //print the generated integer to f1.txt file
    fprintf(fp1, "%d\n", random1);
    fclose(fp1);
    //after finished send a SIGINT signal to parent
    //sleep(1);
    kill(getppid(), SIGINT);
}
void signal_catcher_kill()
{
    printf("\nI am the child [%d], My daddy [%d] killed me\n", getpid(), getppid());
    exit(0);
}
//Function to generate a Random integer in Range [1..100]
//calling by child
int genrateRandom()
{
    srand(time(0) * number);
    return (int)(rand() % 100) + 1;
}