/*
 * Mohammad Ghabin - 1161318
 * Emad Khateeb
 * Mohye Ahmad
 */

/*
 * The PARENT
 */

#include "local.h"

int sem_id;

int main()
{
    static ushort start_val_location[NUMCELLS] = {1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 6, 3, 3, 2, 5, 1, 1}; // initalize semophores at locations in alphabatic order [A, B, C, D, E, F, G, H, I, STOP, NOT_FINISHED, G_NOT_REACHED, H_NOT_REACHED, NON_REACHED, I_NOT_REACHED, A_NOT_REACHED, F_NOT_REACHED]
    int i, status, count;
    pid_t childs_pid[6], c_pid, pid = getpid();
    union semun arg;
    char id[5];

    if (sigset(SIGINT, signal_catcher) == SIG_ERR)
    {
        perror("Sigset can not set SIGINT");
        exit(1);
    }

    /*
   * Create and initialize the semaphores
   */
    if ((sem_id = semget((int)pid, NUMCELLS, IPC_CREAT | 0666)) != -1)
    {
        arg.array = start_val_location;

        if (semctl(sem_id, 0, SETALL, arg) == -1)
        {
            perror("semctl -- parent -- initialization");
            exit(2);
        }
    }
    else
    {
        perror("semget -- parent -- creation");
        exit(3);
    }

    /*
    * Fork the childs processes
    */
    for (i = 0; i < 6; i++)
    {
        if ((c_pid = fork()) == -1)
        {
            perror("fork -- child");
            exit(4);
        }
        else if (c_pid == 0)
        {
            sprintf(id, "%d", i);
            execl("./child", "./child", id, (char *)0);
            perror("execl -- child");
            exit(5);
        }
        else
        {
            //printf("I am the parent => PID = %d, child ID = %d\n", getpid(), c_pid);
            childs_pid[i] = c_pid;
        }
    }

    usleep(50 * 1000); // sleep 100 ms  // sleeps sometime

    count = 0;
    while (count < 10)
    {

        //print_semaphore_cells(sem_id);
        red();
        printf("\n*********************************************************\n");
        printf("*********************** ROUND-%d *************************\n", count + 1);
        printf("*********************************************************\n\n\n");
        reset();
        fflush(stdout);

        // change START_STOP flag to 0 (start) --> all processes wait this flag to be 0 to start (they start at the same time)
        acquire.sem_num = START_STOP;

        if (semop(sem_id, &acquire, 1) == -1)
        {
            perror("semop -- START_STOP -- acquire");
            exit(6);
        }

        usleep(500 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

        // change START_STOP flag to 1 (stop)
        release.sem_num = START_STOP;

        if (semop(sem_id, &release, 1) == -1)
        {
            perror("semop -- START_STOP -- release");
            exit(7);
        }

        // wait until round finished --> round finished when FINISHED_ROUND flag become 0
        waitflag.sem_num = FINISH_ROUND;

        if (semop(sem_id, &waitflag, 1) == -1)
        {
            perror("semop -- FINISHED_ROUND -- waitflag");
            exit(8);
        }

        count++;
        usleep(20 * 1000); // sleep 20 ms  // sleeps sometime
    }

    red();
    printf("\n*********************************************************\n");
    printf("********************** GAME FINISHED ********************\n");
    printf("*********************************************************\n\n\n");
    reset();
    fflush(stdout);

    /* kill childs */
    for (i = 0; i < 6; i++)
    {
        if (kill(childs_pid[i], SIGINT) != 0)
        {
            perror("kill: SIGINT");
            exit(9);
        }
    }

    /* wait childs to die */
    for (i = 0; i < 6; i++)
    {
        if (waitpid(childs_pid[i], &status, 0) == childs_pid[i])
        {
            printf("Process ID %d has terminated\t status = %d\n", childs_pid[i], status);
        }
    }

    /* remove semaphore */
    if (semctl(sem_id, 0, IPC_RMID, 0) == -1)
    {
        perror("semctl: IPC_RMID");
        exit(10);
    }

    return 0;
}

/* print semaphore */
void print_semaphore_cells(int semid)
{
    int i, sem_value;
    for (i = 0; i < NUMCELLS; i++)
    { /* display contents */
        if ((sem_value = semctl(semid, i, GETVAL, 0)) == -1)
        {
            perror("semctl: GETVAL");
            exit(11);
        }

        printf("cell %d has value of %d semaphores\n", i, sem_value);
    }
}

void signal_catcher(int the_sig)
{
    printf("\nThe parent [%d] has received signal %d\n", getpid(), the_sig);
    /* remove semaphore */
    if (semctl(sem_id, 0, IPC_RMID, 0) == -1)
    {
        perror("semctl: IPC_RMID");
        exit(12);
    }
    else{
        printf("the semaphore %d removed successfully", sem_id);
    }
    exit(0);
}