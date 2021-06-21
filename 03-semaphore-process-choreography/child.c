/*
 * Mohammad Ghabin - 1161318
 * Emad Khateeb
 * Mohye Ahmad
 */

/*
 * The CHILD
 */

#include "local.h"

int main(int argc, char *argv[])
{
    pid_t ppid = getppid();

    int sem_id, id;
    int sleep_value[6];

    if (argc != 2)
    {
        fprintf(stderr, "%s process id args\n", argv[0]);
        exit(1);
    }

    if (sigset(SIGINT, signal_catcher) == SIG_ERR)
    {
        perror("Sigset can not set SIGINT");
        exit(2);
    }

    id = atoi(argv[1]);

    if ((sem_id = semget((int)ppid, NUMCELLS, 0)) == -1)
    {
        perror("semget -- child -- access");
        exit(3);
    }

    //printf("P%d \n", id);

    srand((unsigned)getpid()); // each child (process) has a different seed

    // loop forever
    while (1)
    {
        // wait parent to start
        wait_flag_zero(sem_id, START_STOP);

        switch (id)
        {
        case 0:
            /* code of P0 */

            //srand((unsigned) getpid());     // each child (process) has a different seed

            acquire_location(sem_id, LOCATION_A);
            yellow();
            printf("P0 start moving to location G\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            green();
            printf("P0 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, G_REACHED);

            // wait until P0, P1, P2 reach to location G
            wait_flag_zero(sem_id, G_REACHED);

            acquire_location(sem_id, LOCATION_G);
            yellow();
            printf("P0 start moving to location H\n");
            fflush(stdout);

            sleep_value[id] = 2;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            green();
            printf("P0 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, H_REACHED);

            // wait untill location H has more than 3 semaphores (more than 3 processes: P0, P1, P2, P3, P4)
            while (get_val_cell_semaphores(sem_id, LOCATION_H) < 4)
                ; //nothing just wait

            // P0 start moving back to location G
            acquire_location(sem_id, LOCATION_H);
            cyan();
            printf("P0 start moving back to location G\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            magenta();
            printf("P0 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, H_REACHED);

            release_location(sem_id, G_REACHED);

            // wait until P1, P2, P3, P4, P5 reach to location I
            wait_flag_zero(sem_id, I_REACHED);

            acquire_location(sem_id, LOCATION_G);
            cyan();
            printf("P0 start moving back to location A\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_A);
            blue();
            printf("P0 reached to location A (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            acquire_location(sem_id, A_REACHED);
            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value
            release_location(sem_id, A_REACHED);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;
        case 1:
            /* code of P1 */

            // srand((unsigned) getpid());     // each child (process) has a different seed

            acquire_location(sem_id, LOCATION_B);
            yellow();
            printf("P1 start moving to location G\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            green();
            printf("P1 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, G_REACHED);

            // wait until P0, P1, P2 reach to location G
            wait_flag_zero(sem_id, G_REACHED);

            acquire_location(sem_id, LOCATION_G);
            yellow();
            printf("P1 start moving to location H\n");
            fflush(stdout);

            sleep_value[id] = 2;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            green();
            printf("P1 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, H_REACHED);

            // wait until P3 & P4 reach to location H
            wait_flag_zero(sem_id, P3_P4_REACHED_H);

            acquire_location(sem_id, LOCATION_H);
            yellow();
            printf("P1 start moving to location I\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_I);
            green();
            printf("P1 reached to location I (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, I_REACHED);

            // wait until P0 reach to location A
            wait_flag_zero(sem_id, A_REACHED);

            acquire_location(sem_id, LOCATION_I);
            cyan();
            printf("P1 start moving back to location H\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            magenta();
            printf("P1 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, I_REACHED);
            release_location(sem_id, H_REACHED);

            // wait untill location D has 1 semaphore (1 processes: P3) or location E has 1 semaphore (1 processes: P4)
            while (get_val_cell_semaphores(sem_id, LOCATION_D) + get_val_cell_semaphores(sem_id, LOCATION_E) < 1)
                ; //nothing just wait

            acquire_location(sem_id, LOCATION_H);
            cyan();
            printf("P1 start moving back to location G\n");
            fflush(stdout);

            sleep_value[id] = 2;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            magenta();
            printf("P1 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, G_REACHED);

            // wait untill location D has 1 semaphore (1 processes: P3) and location E has 1 semaphore (1 processes: P4)
            while (get_val_cell_semaphores(sem_id, LOCATION_D) + get_val_cell_semaphores(sem_id, LOCATION_E) < 2)
                ; //nothing just wait

            acquire_location(sem_id, LOCATION_G);
            cyan();
            printf("P1 start moving back to location B\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_B);
            blue();
            printf("P1 reached to location B (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;
        case 2:
            /* code of P2 */

            // srand((unsigned) getpid());     // each child (process) has a different seed

            acquire_location(sem_id, LOCATION_C);
            yellow();
            printf("P2 start moving to location G\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            green();
            printf("P2 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, G_REACHED);

            // wait until P0 & P1 reach to location G
            wait_flag_zero(sem_id, G_REACHED);

            acquire_location(sem_id, LOCATION_G);
            yellow();
            printf("P2 start moving to location H\n");
            fflush(stdout);

            sleep_value[id] = 2;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            green();
            printf("P2 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, H_REACHED);

            // wait until P3 & P4 reach to location H
            wait_flag_zero(sem_id, P3_P4_REACHED_H);

            acquire_location(sem_id, LOCATION_H);
            yellow();
            printf("P2 start moving to location I\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_I);
            green();
            printf("P2 reached to location I (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, I_REACHED);

            // wait until P0 reach to location A
            wait_flag_zero(sem_id, A_REACHED);

            acquire_location(sem_id, LOCATION_I);
            cyan();
            printf("P2 start moving back to location H\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            magenta();
            printf("P2 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, H_REACHED);
            release_location(sem_id, I_REACHED);

            // wait untill location D has 1 semaphore (1 processes: P3) or location E has 1 semaphore (1 processes: P4)
            while (get_val_cell_semaphores(sem_id, LOCATION_D) + get_val_cell_semaphores(sem_id, LOCATION_E) < 1)
                ; //nothing just wait

            acquire_location(sem_id, LOCATION_H);
            cyan();
            printf("P2 start moving back to location G\n");
            fflush(stdout);

            sleep_value[id] = 2;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_G);
            magenta();
            printf("P2 reached to location G (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, G_REACHED);

            // wait untill location D has 1 semaphore (1 processes: P3) and location E has 1 semaphore (1 processes: P4)
            while (get_val_cell_semaphores(sem_id, LOCATION_D) + get_val_cell_semaphores(sem_id, LOCATION_E) < 2)
                ; //nothing just wait

            acquire_location(sem_id, LOCATION_G);
            cyan();
            printf("P2 start moving back to location C\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_C);
            blue();
            printf("P2 reached to location C (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;
        case 3:
            /* code of P3 */

            // srand((unsigned) getpid());     // each child (process) has a different seed

            // wait until P0 & P1 & P2 reach to location H
            wait_flag_zero(sem_id, H_REACHED);

            acquire_location(sem_id, LOCATION_D);
            yellow();
            printf("P3 start moving to location H\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            green();
            printf("P3 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, P3_P4_REACHED_H);

            // wait until P4 reach to location H
            wait_flag_zero(sem_id, P3_P4_REACHED_H);

            acquire_location(sem_id, LOCATION_H);
            yellow();
            printf("P3 start moving to location I\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_I);
            green();
            printf("P3 reached to location I (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, I_REACHED);

            // wait until P0 reach to location A
            wait_flag_zero(sem_id, A_REACHED);

            acquire_location(sem_id, LOCATION_I);
            cyan();
            printf("P3 start moving back to location H\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            magenta();
            printf("P3 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, P3_P4_REACHED_H);
            release_location(sem_id, I_REACHED);

            // wait until P5 reach to location F
            wait_flag_zero(sem_id, F_REACHED);

            acquire_location(sem_id, LOCATION_H);
            cyan();
            printf("P3 start moving back to location D\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_D);
            blue();
            printf("P3 reached to location D (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;
        case 4:
            /* code of P4 */

            // srand((unsigned) getpid());     // each child (process) has a different seed

            // wait until P0, P1 & P2 reach to location H
            wait_flag_zero(sem_id, H_REACHED);

            acquire_location(sem_id, LOCATION_E);
            yellow();
            printf("P4 start moving to location H\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            green();
            printf("P4 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, P3_P4_REACHED_H);

            // wait until P3 reach to location H
            wait_flag_zero(sem_id, P3_P4_REACHED_H);

            acquire_location(sem_id, LOCATION_H);
            yellow();
            printf("P4 start moving to location I\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_I);
            green();
            printf("P4 reached to location I (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, I_REACHED);

            // wait until P0 reach to location A
            wait_flag_zero(sem_id, A_REACHED);

            acquire_location(sem_id, LOCATION_I);
            cyan();
            printf("P4 start moving back to location H\n");
            fflush(stdout);

            sleep_value[id] = 3;
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_H);
            magenta();
            printf("P4 reached to location H (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            release_location(sem_id, P3_P4_REACHED_H);
            release_location(sem_id, I_REACHED);

            // wait until P5 reach to location F
            wait_flag_zero(sem_id, F_REACHED);

            acquire_location(sem_id, LOCATION_H);
            cyan();
            printf("P4 start moving back to location E\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 5);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_E);
            blue();
            printf("P4 reached to location E (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;
        case 5:
            /* code of P5 */

            // srand((unsigned) getpid());     // each child (process) has a different seed

            // wait until P0, P1 & P2 reach to location H
            wait_flag_zero(sem_id, H_REACHED);

            acquire_location(sem_id, LOCATION_F);
            yellow();
            printf("P5 start moving to location I\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 7);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_I);
            green();
            printf("P5 reached to location I (in %d seconds)\n", sleep_value[id]);
            fflush(stdout);

            acquire_location(sem_id, I_REACHED);

            // wait until P0 reach to location A
            wait_flag_zero(sem_id, A_REACHED);

            acquire_location(sem_id, LOCATION_I);
            cyan();
            printf("P5 start moving back to location F\n");
            fflush(stdout);

            sleep_value[id] = generate_random(1, 7);
            sleep(sleep_value[id]);

            release_location(sem_id, LOCATION_F);
            blue();
            printf("P5 reached to location F (in %d seconds)\n", sleep_value[id]);
            reset();
            fflush(stdout);

            acquire_location(sem_id, F_REACHED);
            sleep(4); // sleep 4s  // sleeps sometime to gurantee that P3,P4 processes caught flag value
            release_location(sem_id, F_REACHED);
            release_location(sem_id, I_REACHED);

            // decrement FINISH_ROUND flag by 1
            acquire_location(sem_id, FINISH_ROUND);

            // wait untill all processes reached to home locations
            wait_flag_zero(sem_id, FINISH_ROUND);

            usleep(100 * 1000); // sleep 100 ms  // sleeps sometime to gurantee that all processes caught flag value

            // reset FINISH_ROUND flag
            release_location(sem_id, FINISH_ROUND);

            break;

        default:
            break;
        }
    }

    return 0;
}

void acquire_location(int semid, enum locations loc)
{

    acquire.sem_num = loc;

    if (semop(semid, &acquire, 1) == -1)
    {
        perror("semop -- location -- acquire");
        exit(3);
    }
    usleep(10 * 1000); // sleep 10 ms  // sleeps sometime to gurantee that all processes caught flag value
}

void release_location(int semid, enum locations loc)
{

    release.sem_num = loc;

    if (semop(semid, &release, 1) == -1)
    {
        perror("semop -- location -- release");
        exit(4);
    }
    usleep(10 * 1000); // sleep 10 ms  // sleeps sometime to gurantee that all processes caught flag value
}

/* wait until location loc has zero semaphores */
void wait_flag_zero(int semid, enum locations loc)
{

    waitflag.sem_num = loc;

    if (semop(semid, &waitflag, 1) == -1)
    {
        perror("semop -- START_STOP -- waitflag");
        exit(5);
    }
}

/* return number of semaphores (# of processes) in specific location*/
/* in another words, return the value of at specific cell of semaphore array */
int get_val_cell_semaphores(int semid, enum locations loc)
{
    int num_semaphores;

    if ((num_semaphores = semctl(semid, loc, GETVAL, 0)) == -1)
    {
        perror("semctl: GETVAL");
        exit(6);
    }
    return num_semaphores;
}

int generate_random(int min_range, int max_range)
{
    return (int)(min_range + (rand() % (max_range - min_range + 1)));
}

void signal_catcher(int the_sig)
{
    reset();
    printf("\nThe child [%d] has received signal %d\n", getpid(), the_sig);
    exit(0);
}
