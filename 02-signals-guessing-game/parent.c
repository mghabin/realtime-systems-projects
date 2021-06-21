// Mohammad Ghabin - 1161318
// Ahmad Amer
// Emad Khateeb

#include "local.h"

// all print statements is to give more info about the status of each process

int main()
{
    pid_t pid[2];
    int count1 = 0, count2 = 0;
    //get the current path
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
    {
        printf("Current working dir: %s\n", cwd);
    }
    else
    {
        perror("getcwd() error");
        exit(-5);
    }
    

    printf("\nMy process ID is %d\n", getpid());
    pid[0] = fork();
    if (pid[0] < 0)
    {
        printf("fork failure ... getting out\n");
        exit(-1);
    }
    else if (pid[0] == 0)
    {
        execlp(strcat(cwd, "/child1"), "child1", (char *)NULL);
        perror("exec failure ");
        exit(-2);
    }
    else
    {
        pid[1] = fork();
        if (pid[1] < 0)
        {
            printf("fork failure ... getting out\n");
            exit(-3);
        }
        else if (pid[1] == 0)
        {
            execlp(strcat(cwd, "/child2"), "child2", (char *)NULL);
            perror("exec failure ");
            exit(-4);
        }
        else
        {
            printf("I am the parent => My PID = %d, child1 ID = %d, child2 ID = %d\n", getpid(), pid[0], pid[1]);
            //code of Parent here
            //Parent sensitive to signal SIGINT
            if (sigset(SIGINT, signal_catcher_INT) == SIG_ERR)
            {
                perror("Sigset can not set SIGINT");
                exit(SIGINT);
            }
            //Parent sensitive to signal SIGQUIT
            if (sigset(SIGQUIT, signal_catcher_QUIT) == SIG_ERR)
            {
                perror("Sigset can not set SIGQUIT");
                exit(SIGQUIT);
            }
            //Wait 5 seconds before starts
            printf("In 2 seconds, I will send a SIGUSR1 to my 2 childs\n");
            printf("--------------------------------------------------------------------------------\n");
            printf("--------------------------------------------------------------------------------\n\n");
            sleep(2);

            //Make a loop to check the codition of the game
            while (count1 < 10 && count2 < 10)
            {
                //Send 2 USR1 signal to both 2 childs
                kill(pid[0], SIGUSR1);
                kill(pid[1], SIGUSR1);

                //This loop is to wait until receive SIGINT from 1'st child & SIGQUIT from 2nd child
                while (!quit || !inter)
                {
                    //printf("%d\n", killCounter);
                    if (killCounter++ < 300)
                        sleep(1);
                    else
                        exit(-9);
                }
                //child will be here after execute the function of catching signals SIGINT, SIGQUIT
                //Decide who is the winner of each round
                if (num1 > num2)
                {
                    count1++;
                }
                else if (num2 > num1)
                {
                    count2++;
                }
                else
                {
                    count1++;
                    count2++;
                }
                //print who is the two counter each round (the winner in each round is the one who his counter incremented)
                printf("\nCount 1 value is: %d\nCount 2 value is: %d\n\n", count1, count2);
                //Delete the TXT files
                del = remove("p1.txt");
                if (!del)
                    printf("P1.txt is Deleted successfully\n");
                else
                    printf("P1.txt is not Deleted\n");

                del = remove("p2.txt");
                if (!del)
                    printf("P2.txt is Deleted successfully\n");
                else
                    printf("P2.txt is not Deleted\n");

                printf("\n\n---------------------------------Round Finished---------------------------------\n");
                printf("--------------------------------------------------------------------------------\n\n");

                //change these values for next round(loop)
                inter = false;
                quit = false;
                //sleep(1);
            }
            printf("\n\n----------------------------------Game Finished---------------------------------\n");
            printf("--------------------------------------------------------------------------------\n\n");
            //After finished loop we can decide who is the final winner of the game
            //by comparing the counters for each child
            if (count1 > count2)
                printf("----------Child 1 has reached to 10 first, Child [%d] is the Winner----------\n", pid[0]);
            else if (count2 > count1)
                printf("----------Child 2 has reached to 10 first, Child [%d] is the Winner----------\n", pid[1]);
            else
                printf("Both childs 1 & 2 has reached to 10, Child [%d] & Child [%d] are the Winners\n", pid[0], pid[1]);
            printf("--------------------------------------------------------------------------------\n\n\n\n");

            //kill the childs and quit
            kill(pid[0], SIGQUIT);
            kill(pid[1], SIGQUIT);
            sleep(1);
            printf("\nI am the Parent [%d], i will end my process and close the program\n", getpid());
            exit(0);
        }
    }
    return (0);
}

//For Parent
//This function is to catch the SIGINT signal which sent to Parent
void signal_catcher_INT(int the_sig)
{
    printf("\nThe Parent [%d] has received signal %d\n", getpid(), the_sig);
    //open file p1.txt for Reading
    if ((fp1 = fopen("p1.txt", "r")) == NULL)
    {
        printf("Error! opening file 1!! \n");
        exit(1);
    }
    //Read an integer value from p1.txt file and print it
    fscanf(fp1, "%d", &num1);
    printf("Random 1 = %d\n", num1);
    fclose(fp1);
    inter = true;
    sleep(1);
}

//For Parent
//This function is to catch the SIGINT signal which sent to Parent
void signal_catcher_QUIT(int the_sig)
{
    printf("\nThe Parent [%d] has received signal %d\n", getpid(), the_sig);
    //open file p2.txt for Reading
    if ((fp2 = fopen("p2.txt", "r")) == NULL)
    {
        printf("Error! opening file 2!!\n");
        exit(1);
    }
    //Read an integer value from p1.txt file and print it
    fscanf(fp2, "%d", &num2);
    printf("Random 2 = %d\n", num2);
    fclose(fp2);
    quit = true;
    sleep(1);
}
