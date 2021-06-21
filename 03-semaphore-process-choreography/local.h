/*
 * Mohammad Ghabin - 1161318
 * Emad Khateeb
 * Mohye Ahmad
 */

#ifndef __LOCAL_H_
#define __LOCAL_H_

/*
 * Common header file: parent, childs
 */

#include <stdio.h>
#include <unistd.h>    // needed for fork() function, ...
#include <stdlib.h>    // needed for exit() function, ...
#include <sys/types.h> // needed for getpid() function, ...
#include <sys/ipc.h>   // needed for semaphore
#include <sys/sem.h>   // needed for semaphore
#include <sys/wait.h>  // needed for waitpid() function
#include <signal.h>    // needed for kill() function, ...

#define NUMCELLS 17

/* This declaration is *MISSING* is many solaris environments.
   It should be in the <sys/sem.h> file but often is not! If
   you receive a duplicate definition error message for semun
   then comment out the union declaration.
   */

// union semun {
//   int              val;
//   struct semid_ds *buf;
//   ushort          *array;
// };

struct sembuf acquire = {0, -1, SEM_UNDO},
              release = {0, 1, SEM_UNDO},
              waitflag = {0, 0, SEM_UNDO}; // wait untill specific cell has 0 semaphores

enum locations
{
  LOCATION_A,
  LOCATION_B,
  LOCATION_C,
  LOCATION_D,
  LOCATION_E,
  LOCATION_F,
  LOCATION_G,
  LOCATION_H,
  LOCATION_I,
  START_STOP,
  FINISH_ROUND,
  G_REACHED,
  H_REACHED,
  P3_P4_REACHED_H,
  I_REACHED,
  A_REACHED,
  F_REACHED
};

enum locations location;


void print_semaphore_cells(int);
void release_location(int, enum locations);
void acquire_location(int, enum locations);
void wait_flag_zero(int, enum locations);
int get_val_cell_semaphores(int, enum locations);
void signal_catcher(int);
int generate_random(int, int);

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
