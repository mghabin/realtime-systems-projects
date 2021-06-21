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
    if (sigset(SIGUSR1, signal_catcher_C2) == SIG_ERR)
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
        // printf("\n.2.%d\n", stat);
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

//For child 2
//This function is to catch the SIGUSR1 signal which sent to second child
void signal_catcher_C2(int the_sig)
{
    printf("\nThe child [%d] has received signal %d\n", getpid(), the_sig);
    //open file p2.txt for writing
    fp2 = fopen("p2.txt", "w");
    //generate random number [1..100]
    random2 = genrateRandom2();
    //printf("random 2 = %d\n", random2);
    //print the generated integer to f2.txt file
    fprintf(fp2, "%d\n", random2);
    fclose(fp2);
    //after finished send a SIGINT signal to parent
    //sleep(1);
    kill(getppid(), SIGQUIT);
}
void signal_catcher_kill()
{
    printf("\nI am the child [%d], My daddy [%d] killed me\n", getpid(), getppid());
    exit(0);
}
//Function to generate a Random integer in Range [1..100]
//calling by another child to have a two different random numbers for each child
int genrateRandom2()
{
    srand(time(0));
    return (int)(rand() % 100) + 1;
}