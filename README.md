# 42Tokyo - Philosophers

## About The Project
The objective of this project is to simulate the classic "Dining Philosophers" problem. It serves as an introduction to the basics of threading a process and explores how to work on the same memory space across multiple threads.

This project requires a solid understanding of concurrent programming, specifically focusing on thread creation, synchronization, and the prevention of data races and deadlocks using mutexes.

## Build
You can compile the project using the included Makefile to generate the executable (`philo`):
* `make` - Compiles the source files and generates the executable (`philo`).
* `make clean` - Removes the object files and the object directory.
* `make fclean` - Removes the object files, the object directory, and the generated `philo` executable.
* `make re` - Re-compiles the entire project from scratch.

## How to Test / Use
Since this project builds a standalone executable, you can run it directly by passing the required simulation parameters as arguments:

```bash
# 1. Build the program
make

# 2. Run the executable with the simulation parameters
# Usage: ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
./philo 5 800 200 200
```

## Timeline
* **Duration:** May 2025 - Aug 2025
(Note: Developed concurrently alongside other Rank 03 projects during this period)

## Final Grade
* **100 / 100** 

## What I Learned
Through this project, I gained practical experience in concurrent programming in C:
* **Multithreading:** Mastering `pthread_create` and `pthread_join` to spawn and manage multiple threads within a single process.
* **Synchronization (Mutexes):** Using `pthread_mutex_init`, `pthread_mutex_lock`, and `pthread_mutex_unlock` to protect shared resources (like the forks and output state) from concurrent access issues.
* **Concurrency Issues:** Understanding and actively preventing complex concurrency issues such as data races, deadlocks, and thread starvation.
