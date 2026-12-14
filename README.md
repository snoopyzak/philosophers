# Philosophers

![Language](https://img.shields.io/badge/language-C-blue)
![Concurrency](https://img.shields.io/badge/concurrency-pthreads-green)
![School](https://img.shields.io/badge/1337-42%20Network-black)
[![CI](https://github.com/snoopyzak/philosophers/actions/workflows/ci.yml/badge.svg)](https://github.com/snoopyzak/philosophers/actions/workflows/ci.yml)

My solution to the **dining philosophers problem**, a classic concurrency exercise, using POSIX threads and mutexes.

## The problem

`N` philosophers sit around a table with one fork between each pair of neighbours. To eat, a philosopher needs both the left and the right fork. Each philosopher repeatedly **eats → sleeps → thinks**. If one goes `time_to_die` ms without starting a meal, they die and the simulation stops.

The goal is a program in which nobody starves when survival is possible, with no deadlocks and no data races, and in which a death is reported within 10 ms.

## Usage

```bash
cd philo && make
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [meals_required]
```

```bash
./philo 5 800 200 200       # runs forever, nobody dies
./philo 5 800 200 200 7     # stops once everyone has eaten 7 times
./philo 4 310 200 100       # a philosopher dies
```

Output format: `<timestamp_ms> <philosopher_id> <action>`

## Design

- **One thread per philosopher**, plus a **monitor thread** that checks for deaths and for the meal limit.
- **One mutex per fork.** Even-numbered philosophers pick their forks up in the opposite order from odd-numbered ones. This breaks the circular wait, so deadlock cannot happen.
- **Staggered start and fair rotation.** Even philosophers start half a meal late. When `N` is odd, each philosopher thinks for `2 × time_to_eat − time_to_sleep` ms, so the same philosopher cannot keep winning the forks.
- **Shared state** (last meal time, meal count, running flag) is protected by its own mutexes. The death message and the stop flag are updated together under one lock, so nothing is printed after a death.
- **Precise sleeping:** short `usleep` steps in a loop with a time check, instead of one long sleep that could overshoot.

Checked with ThreadSanitizer (`-fsanitize=thread`): no data races reported.

## What I learned

- Thread creation and joining, mutexes, and spotting data races
- Deadlock conditions (circular wait) and how lock ordering removes them
- How unreliable timing is under the OS scheduler, and how to design around it
