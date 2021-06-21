/*
 * Mohammad Ghabin - 1161318
 * Emad Khateeb
 * Mohye Ahmad
 */

#include "local.h"

int getIntegerRandomly(int, int);
void players_BallSeeker(Memory *);
pthread_t getDestinationRandomly(playerInfo *);
int getIndexPlayer(playerInfo *, pthread_t);

pthread_mutex_t throwBall_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t catchBall_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t threads[NUM_THREADS];
Memory memory;


int shm_id;
Memory *shmptr;

int condition = 1;

int main()
{
    int i;
    pid_t pid = getpid();

    // Seed for random
    srand((unsigned int)time(NULL));

    // Create, attach the memory
    if ((shm_id = shmget((int)pid, sizeof(memory), IPC_CREAT | 0666)) != -1)
    {
        if ((shmptr = (Memory *)shmat(shm_id, 0, 0)) == (Memory *)-1)
        {
            perror("shmptr -- attach");
            exit(1);
        }
    }
    else
    {
        perror("shm_id -- creation");
        exit(2);
    }

    // Initialize Memory structure for players
    memory.players[0].playerOrSeeker = 's'; // s -> seeker
    memory.players[0].numberOfFailures = 0;
    memory.players[0].position = -1;
    memory.players[0].height = getIntegerRandomly(160, 190);
    memory.players[0].hasBall = 0;

    for (i = 1; i < NUM_THREADS; i++)
    {
        memory.players[i].playerOrSeeker = 'p'; // p -> player
        memory.players[i].numberOfFailures = 0;
        memory.players[i].position = i;
        memory.players[i].height = getIntegerRandomly(160, 190);
        memory.players[i].hasBall = 0;
    }
    memory.players[1].hasBall = 1;
    memory.sync = 0;

    memcpy(shmptr, (char *)&memory, sizeof(memory));

    red();
    for (i = 0; i < NUM_THREADS; i++)
    {
        printf("player or seeker: %c\n", memory.players[i].playerOrSeeker);
        printf("numberOfFailures: %d\n", memory.players[i].numberOfFailures);
        printf("position: %d\n", memory.players[i].position);
        printf("height: %d\n", memory.players[i].height);
        printf("has ball or not: %d\n\n", memory.players[i].hasBall);
    }
    reset();
    printf("*******************************");
    printf("\n\n");

    pthread_mutex_lock(&throwBall_mutex);
    pthread_mutex_lock(&catchBall_mutex);
    // Create threads
    for (i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, (void *)players_BallSeeker, (void *)&memory);
        memory.players[i].threadID = threads[i];
    }
    pthread_mutex_unlock(&throwBall_mutex);
    pthread_mutex_unlock(&catchBall_mutex);

    // Main thread join sis threads (wait)
    for (i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Detach memory
    if (shmdt(shmptr) != 0)
    {
        perror("shm -- detach");
        exit(3);
    }

    // Remove memory
    if (shmctl(shm_id, IPC_RMID, (struct shmid_ds *)0) != 0)
    {
        perror("shm -- remove");
        exit(4);
    }
    return 0;
}

void players_BallSeeker(Memory *myMemory)
{
    int i = 0;
    int seekerIndex, playerThrowIndex, destinationPlayerIndex;

    while (condition)
    {
        if (myMemory->players[getIndexPlayer(myMemory->players, pthread_self())].playerOrSeeker == 's')
        {
            // seeker code

            pthread_mutex_lock(&catchBall_mutex);
            // wait sometime to gurantee that player has the ball throw it (lock the throwball memory)
            usleep(10000);

            // after ball thown then seeker will try to catch it
            pthread_mutex_lock(&throwBall_mutex);

            // get index of seeker and player thown the ball to change their info
            seekerIndex = getIndexPlayer(myMemory->players, pthread_self());
            playerThrowIndex = getIndexPlayer(myMemory->players, myMemory->thowBall.threadID);

            // seeker will try to catch the ball
            myMemory->catchBall.seekerHeight = myMemory->players[seekerIndex].height;
            // jump or not
            if (getIntegerRandomly(0, 1) == 1)
            {
                //jump
                myMemory->catchBall.seekerJumpHeight = getIntegerRandomly(10, 50);
            }
            else
            {
                //not jump
                myMemory->catchBall.seekerJumpHeight = 0;
            }
            blue();
            printf("thread %d is the seeker\n", myMemory->players[seekerIndex].threadID);
            printf("thread %d height is %d\n", myMemory->players[seekerIndex].threadID, myMemory->catchBall.seekerHeight);
            printf("thread %d jump height is %d\n", myMemory->players[seekerIndex].threadID, myMemory->catchBall.seekerJumpHeight);

            // if seeker can catch ball or not
            if ((myMemory->catchBall.seekerHeight + myMemory->catchBall.seekerJumpHeight) >= (myMemory->thowBall.playerHeight + myMemory->thowBall.playerJumpHeight))
            {
                // seeker caught ball
                myMemory->catchBall.threadID = myMemory->players[seekerIndex].threadID;
                myMemory->players[seekerIndex].hasBall = 1;
                myMemory->players[seekerIndex].playerOrSeeker = 'p';
                myMemory->players[seekerIndex].position = myMemory->players[playerThrowIndex].position;
                myMemory->players[playerThrowIndex].position = -1;
                myMemory->players[playerThrowIndex].numberOfFailures += 1;
                myMemory->players[playerThrowIndex].playerOrSeeker = 's';
                printf("thread %d (seeker) caught the ball\n", myMemory->catchBall.threadID);
            }


            pthread_mutex_unlock(&throwBall_mutex);
            pthread_mutex_unlock(&catchBall_mutex);

            // stop and wait signal from parent to start new round
            while(myMemory->sync == 0){
                usleep(10000);
            }
        }
        else
        {
            // player code

            if (myMemory->players[getIndexPlayer(myMemory->players, pthread_self())].hasBall)
            {
                // Sender code

                pthread_mutex_lock(&throwBall_mutex);
                usleep(200000);
                myMemory->sync = 0;
                playerThrowIndex = getIndexPlayer(myMemory->players, pthread_self());
                // throw the ball
                myMemory->thowBall.threadID = myMemory->players[playerThrowIndex].threadID;
                myMemory->thowBall.playerHeight = myMemory->players[playerThrowIndex].height;
                myMemory->thowBall.destinationThreadID = getDestinationRandomly(myMemory->players); // destination thread

                // jump or not
                if (getIntegerRandomly(0, 1) == 1)
                {
                    //jump
                    myMemory->thowBall.playerJumpHeight = getIntegerRandomly(10, 50);
                }
                else{
                    // not jump
                    myMemory->thowBall.playerJumpHeight = 0;
                }
                // gain extra 10 - 250 cm
                myMemory->thowBall.playerJumpHeight += getIntegerRandomly(10, 250);


                myMemory->players[playerThrowIndex].hasBall = 0;
                yellow();
                printf("thread %d has the ball\n", myMemory->thowBall.threadID);
                printf("destination is thread %d\n", myMemory->thowBall.destinationThreadID);
                printf("thread %d height is %d\n", myMemory->thowBall.threadID, myMemory->thowBall.playerHeight);
                printf("thread %d jump height is %d\n\n", myMemory->thowBall.threadID, myMemory->thowBall.playerJumpHeight);

                pthread_mutex_unlock(&throwBall_mutex);

                // stop and wait signal from parent to start new round
                while(myMemory->sync == 0){
                    usleep(10000);
                }
            }
            else
            {
                // reciever and rest of players code
                // sleep sometime and keep checking if iam the receiver of ball or not
                usleep(200000);
                pthread_mutex_lock(&catchBall_mutex);
                pthread_mutex_lock(&throwBall_mutex);
                usleep(100000);
                // check if i am the receiver or not
                if (pthread_equal(pthread_self(), myMemory->thowBall.destinationThreadID))
                {
                    // receiver code

                    magenta();
                    destinationPlayerIndex = getIndexPlayer(myMemory->players, myMemory->thowBall.destinationThreadID);
                    printf("\nthread %d is the receiver\n", myMemory->players[destinationPlayerIndex].threadID);

                    // if the seeker doesn't catch the ball then catch it
                    if (!pthread_equal(myMemory->catchBall.threadID, myMemory->players[seekerIndex].threadID))
                    {
                        // destination player caught the ball
                        myMemory->catchBall.threadID = myMemory->players[destinationPlayerIndex].threadID;
                        myMemory->players[destinationPlayerIndex].hasBall = 1;
                        printf("thread %d (receiver) caught the ball\n\n", myMemory->catchBall.threadID);
                    }
                    usleep(500000);
                    myMemory->sync = 1;
                    pthread_mutex_unlock(&throwBall_mutex);
                    pthread_mutex_unlock(&catchBall_mutex);
                }
                else{
                    // other players code
                    pthread_mutex_unlock(&throwBall_mutex);
                    pthread_mutex_unlock(&catchBall_mutex);
                    while(myMemory->sync == 0)
                    {
                        usleep(10000);
                    }
                }
            }
        }
        reset();
        // Stop condition of the game
        for (i = 0; i < NUM_THREADS; i++)
        {
            if (myMemory->players[i].numberOfFailures >= 5)
            {
                condition = 0;
                printf("********GAME FINISHED********\n");
            }
        }
    }
}

int getIntegerRandomly(int minRange, int maxRange)
{
    int threshold = maxRange - minRange + 1;
    int i = (rand() % threshold) + minRange;
    return i;
}

int getIndexPlayer(playerInfo *players, pthread_t thread)
{
    int i;
    for (i = 0; i < NUM_THREADS; i++)
    {
        if (pthread_equal(players[i].threadID, thread))
        {
            return i;
        }
    }
    return -1;
}

pthread_t getDestinationRandomly(playerInfo *playersInfo)
{
    int i, j = 0;
    pthread_t choices[NUM_THREADS - 2];
    for (i = 0; i < NUM_THREADS; i++)
    {
        if ((playersInfo[i].hasBall == 0) && (playersInfo[i].playerOrSeeker == 'p'))
        {
            choices[j] = playersInfo[i].threadID;
            j++;
        }
    }
    int index = getIntegerRandomly(0, NUM_THREADS - 3);
    return choices[index];
}

// float getFloatRandomly(float minRange, float maxRange)
// {
//     float threshold = maxRange - minRange;
//     float f = (((float)rand() / (float)(RAND_MAX)) * threshold) + minRange;
//     return f;
// }