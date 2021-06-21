# Real-Time & Embedded Systems Projects

Course projects from Birzeit University (2020–2021): Linux/Unix multi-processing, IPC and threads in C; PIC16F877A firmware in assembly; and a small Python HTTP server. Lab handouts and code from other students are not included.

| # | Project | Tech | Course | Team |
|---|---|---|---|---|
| 01 | [Shared memory server over sockets](01-distributed-shared-memory) | C, TCP sockets, pthreads, mutexes | ENCS531, Fall 2020 | Mohammad Ghabin, Malak Ibrahim, Ayman Salman |
| 02 | [Guessing game with signals](02-signals-guessing-game) | C, `fork`/`exec`, `SIGUSR1`/`SIGINT`/`SIGQUIT` | ENCS4330, Spring 2021 | Mohammad Ghabin, Ahmad Amer, Emad Khateeb |
| 03 | [Process choreography with semaphores](03-semaphore-process-choreography) | C, System V semaphores | ENCS4330, Spring 2021 | Mohammad Ghabin, Emad Khateeb, Mohye Ahmad |
| 04 | [Ball-catching game with POSIX threads](04-pthreads-ball-game) | C, pthreads, mutexes | ENCS4330, Spring 2021 | Mohammad Ghabin, Emad Khateeb, Mohye Ahmad |
| 05 | [Maternity incubator monitor](05-pic-incubator-monitor) | PIC16F877A assembly, multiplexer, LCD, Proteus | ENCS4330, Spring 2021 | Mohammad Ghabin, Emad Khateeb, Mohye Ahmad |
| 06 | [Minimal HTTP server](06-python-http-server) | Python `socketserver` / `http.server` | ENCS436 Computer Networks, Fall 2020 | Mohammad Ghabin |

**Platform:** the C projects were written, built and run on macOS, and the original binaries were macOS builds. They use POSIX and System V APIs, so they should also build on Linux with two caveats: project 03 needs the `union semun` declaration in `local.h` uncommented (glibc doesn't define it), and `sigset()` is deprecated on Linux, though it still works. The PIC project builds with MPLAB (MPASM) and simulates in Proteus.

These are student projects. Expect blocking `sleep()` calls, busy-waits and `gets()` in places.

---

## 01 · Shared memory server over sockets

The assignment asked for a shared memory that processes on different machines can use, communicating over sockets.

Our version uses a multi-threaded TCP server (port 7000, one thread per client). It keeps a linked list of named memories, each 1,024 bytes, with up to 10 attached clients and its own mutex. Clients send text commands:

- `CREATE id`: create the memory, or attach to it if it exists
- `LOCK id` / `UNLOCK id`: take or release the memory's mutex. Only the client holding the lock can unlock it.
- `READ id` / `WRITE id`: need the client to be attached and holding the lock
- `DELETE id`: detach. The memory is freed when the last client leaves.
- `Quit`

Every rejected operation sends the reason back to the client.

```bash
cc -o server server.c -lpthread && ./server
cc -o client client.c && ./client        # run several clients in separate terminals
```

The memories live on the central server, not as a copy on each machine as the brief described. The client connects to `127.0.0.1`; change `inet_addr("127.0.0.1")` in `client.c` to run clients on other machines.

## 02 · Guessing game with signals

A parent process forks and `exec`s two children. Each round:
1. The parent signals both children with `SIGUSR1`.
2. Each child picks a random number from 1 to 100, writes it to `p1.txt` / `p2.txt` and tells the parent it's done (`SIGINT` from child 1, `SIGQUIT` from child 2).
3. The parent reads both files, gives the round to the higher number (a tie counts for both) and deletes the files.

The first child to win 10 rounds wins the game.

```bash
cc -o child1 child1.c && cc -o child2 child2.c && cc -o parent parent.c && ./parent
```

Run `./parent` from this folder, because it finds the child binaries through the current directory.

## 03 · Process choreography with semaphores

The parent forks six processes (P0–P5) that move between locations A–I following a fixed choreography. For example, P0–P2 meet at G, then walk together to H, which releases P3 and P4. The whole sequence repeats 10 times.

Coordination uses a set of 17 System V semaphores: one per location plus "flag" semaphores that processes wait on until they reach zero. A few steps also poll semaphore values. At the end, the parent kills the children and removes the semaphore set. `run.png` shows a run.

```bash
cc -o child child.c && cc -o parent parent.c && ./parent
```

## 04 · Ball-catching game with POSIX threads

Four threads play a throw-and-catch game. Three are players and one is the ball-seeker, each with a random height of 160–190 cm.
- **A throw** reaches the thrower's height plus 10–250 cm, plus 10–50 cm more if the thrower jumps.
- **A catch** succeeds if the seeker's reach, including a random 10–50 cm jump, is at least the ball's height.
- **Losing the ball** makes that player the new seeker.

The game ends when someone has been the seeker 5 times. Throws and catches are guarded by two mutexes, and the threads share one game-state struct. The program also creates and fills a System V shared-memory segment, but the threads work on the in-process struct, not on that segment.

```bash
cc -o parent parent.c -lpthread && ./parent
```

## 05 · Maternity incubator monitor

PIC16F877A firmware that monitors 16 incubators. Each incubator has a digital heartbeat-alarm line and an analog temperature line. The firmware selects each incubator through a multiplexer from `PORTD`.

On an alarm, the firmware:
- turns on a buzzer
- shows the incubator as a letter (A–P) on row 1 of a 16×2 LCD
- shows the reason on row 2: `L` (low temperature), `H` (high temperature) or `K` (heartbeat)
- steps through every incubator in alarm, one per second, and blinks the screen while any alarm is active

A push button on the external interrupt (`RB0`) turns off the buzzer.

Files: `main.asm`, `main.hex`, `schematic.pdsprj` (Proteus) and `schematic.pdf`.

## 06 · Minimal HTTP server

Part of a Computer Networks project. It is built on Python's `socketserver` and `http.server`, listens on port 7000, logs each client's IP, port and request line, and serves three routes: `/1` (a generated HTML page showing the client's IP and port), `/2` (`index.html`) and `/3` (`image.jpg`, a placeholder test image). Anything else returns an error message.

```bash
python3 TCPServer.py
```
