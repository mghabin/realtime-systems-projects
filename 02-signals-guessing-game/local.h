

/* local header file for parent-child */

#ifndef __LOCAL_H_
#define __LOCAL_H_

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>


void signal_catcher_INT(int);
void signal_catcher_QUIT(int);
void signal_catcher_C1(int);
void signal_catcher_C2(int);
void signal_catcher_kill();
int genrateRandom();
int genrateRandom2();

FILE *fp1, *fp2;
int random1, random2, num1, num2, del;
bool inter = false, quit = false;
int number = 12;
int killCounter = 0; // kill processes after 300 seconds,

#endif
