/*
 * Mohammad Ghabin - 1161318
 * Emad Khateeb
 * Mohye Ahmad
 */

#ifndef __LOCAL_H_
#define __LOCAL_H_

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/shm.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>


#define NUM_THREADS 4

// Here are the used structure for the process in general

typedef struct playerInfo {
    char playerOrSeeker; // at the current time p -> player, s -> seeker
    pthread_t threadID;
    int height; // generated at initiallization
    int numberOfFailures; // indictes number of times this player has been ball-seeker
    int position; // 1, 2, 3 or -1 for seeker
    int hasBall; // 0 mean false, 1 mean true

} playerInfo;


typedef struct throwBallTransaction {
    pthread_t threadID; // thread id of who throw the ball
    int playerHeight; // read from static memory
    int playerJumpHeight; // generated at runtime
    pthread_t destinationThreadID; // as the name tells
} throwBallTransaction;


typedef struct catchBallTransaction {
    pthread_t threadID; // thread id of who catch the ball
    int seekerHeight; // read from memory
    int seekerJumpHeight; // generated at runtime
} catchBallTransaction;


typedef struct MemoryNode
{
    playerInfo players[NUM_THREADS];
    throwBallTransaction thowBall;
    catchBallTransaction catchBall;
    int sync; // 1 true, 0 false
}Memory;

void black()
{
  printf("\033[0;30m");
}

void red()
{
  printf("\033[1;31m");
}

void green()
{
  printf("\033[0;32m");
}

void yellow()
{
  printf("\033[1;33m");
}

void blue()
{
  printf("\033[0;34m");
}

void magenta()
{
  printf("\033[0;35m");
}

void cyan()
{
  printf("\033[0;36m");
}

void reset()
{
  printf("\033[0m");
}

#endif