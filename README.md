*This project has been created as part of the 42 curriculum by eralaima.*

# Codexion

## Description

Codexion is a 42 School project designed to explore multithreading with `pthreads` while mastering essential data structures such as **queues** for FIFO scheduling and **heaps** for Earliest Deadline First scheduling.

The simulation models multiple coders sitting around a circular table in a coworking space. At the center of the table is a shared quantum compiler, while USB **dongles** are distributed around the table.

Each coder can:

- **Compile** quantum code
- **Debug** their code
- **Refactor** their code
- Repeat the cycle until the simulation finishes

A coder's activity state is mutually exclusive. A coder cannot compile, debug, or refactor more than one activity at the same time.

### Simulation Rules

- The number of dongles is equal to the number of coders.
- Each coder must acquire two adjacent dongles before compiling.
- Both dongles must be held for the entire compilation phase.
- After compiling, a coder releases both dongles and starts debugging.
- After debugging, the coder starts refactoring.
- Once refactoring is complete, the coder attempts to compile again.
- The simulation terminates when all coders meet the required compilation count.
- The simulation terminates immediately if any coder experiences burnout.

> Coders should avoid **burnout** at all costs. If even one coder burns out, the simulation ends immediately.

```
+---------+     +-----------+     +-----------+     +-------------+
| Waiting | --> | Compiling | --> | Debugging | --> | Refactoring |
+---------+     +-----------+     +-----------+     +-------------+
      ^                                                    |
      |                                                    |
      +----------------------------------------------------+
```

### Example Output

```bash
./codexion 5 1000 20 20 20 1 10 fifo
[0ms] 1 has taken a dongle
[0ms] 1 has taken a dongle
[0ms] 1 is compiling
[0ms] 3 has taken a dongle
[0ms] 3 has taken a dongle
[0ms] 3 is compiling
[20ms] 1 is debugging
[20ms] 3 is debugging
[30ms] 5 has taken a dongle
[30ms] 5 has taken a dongle
[30ms] 5 is compiling
[40ms] 1 is refactoring
[40ms] 3 is refactoring
[50ms] 5 is debugging
[50ms] 4 has taken a dongle
[60ms] 4 has taken a dongle
[60ms] 4 is compiling
[70ms] 5 is refactoring
[80ms] 4 is debugging
[80ms] 2 has taken a dongle
[80ms] 2 has taken a dongle
[80ms] 2 is compiling
[100ms] 4 is refactoring
[100ms] 2 is debugging
[120ms] 2 is refactoring
All coders have compiled successfully.
```

---

## Instructions

### Installation

Clone the repository and navigate into the project directory:

```bash
git clone <repository-url>
cd <repository-directory>
```

### Compilation

Compile the project using the standard Makefile rules:

| Rule | Description |
| --- | --- |
| `make all` | Compiles the source files into the `codexion` executable |
| `make clean` | Removes all object files |
| `make fclean` | Removes all object files and the `codexion` executable |
| `make re` | Performs a complete rebuild using `fclean` followed by `all` |

The project is compiled with the following compiler flags:

```bash
cc -Wall -Wextra -Werror -pthread
```

### Execution

Run the program using the following command:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

Example:

```bash
./codexion 5 1000 20 20 20 1 10 fifo
```

### Arguments

| Argument | Unit / Type | Description |
| --- | --- | --- |
| `number_of_coders` | Integer | Number of coders and dongles in the simulation |
| `time_to_burnout` | Milliseconds | Maximum time allowed between the start of compilations |
| `time_to_compile` | Milliseconds | Time required for a coder to compile while holding two dongles |
| `time_to_debug` | Milliseconds | Time spent debugging after compilation |
| `time_to_refactor` | Milliseconds | Time spent refactoring before requesting dongles again |
| `number_of_compiles_required` | Integer | Number of successful compilations required per coder |
| `dongle_cooldown` | Milliseconds | Time a dongle remains unavailable after being released |
| `scheduler` | `fifo` or `edf` | Scheduling policy used to arbitrate dongle requests |

---

## Blocking Cases Handled

Concurrency introduces several challenges that must be addressed to prevent deadlocks, starvation, race conditions, and unnecessary CPU usage.

### Starvation Prevention

#### FIFO Queue

The FIFO scheduler uses a linked-list queue to preserve request order.

When a coder requests access to the dongles:

1. The coder is added to the queue.
2. The scheduler checks whether both dongles are available.
4. The coder is allowed to compile when its request reaches the front of the queue.

#### EDF Heap

The EDF scheduler uses a priority heap to order requests by deadline.

The coder with the earliest deadline receives priority. After a coder releases its dongles, waiting coders are awakened and the heap is evaluated again.

The scheduler ensures that coders approaching burnout are served first while still allowing independent parts of the ring to make progress concurrently.

| Value | Full Name | Behavior |
| --- | --- | --- |
| FIFO | First In, First Out | Awards dongles to the coder whose request arrived first |
| EDF | Earliest Deadline First | Prioritizes the coder with the earliest compilation deadline |

For EDF scheduling, the deadline is calculated as: **deadline = last_compile_start + time_to_burnout**


### Deadlock Prevention

Since each coder requires two adjacent dongles, naive locking can result in a circular wait.

The scheduler coordinates access to the dongles and ensures that coders do not hold one dongle indefinitely while waiting for another. This prevents the system from entering a permanent deadlock.

### Cooldown Management

After a dongle is released, it remains unavailable until its cooldown period has elapsed.

Before assigning a dongle to a new coder, the scheduler verifies that: **current_time >= last_release_time + dongle_cooldown**

### Accurate Burnout Detection

A dedicated monitoring thread independently checks the burnout deadline of every coder.

The monitor:

- Iterates through all coders continuously
- Uses a short `usleep` interval between checks
- Locks only the burnout mutex of the coder currently being inspected
- Detects burnout quickly
- Ensures that burnout messages are logged within the required time limit

### Log Serialization

Standard output is protected by a dedicated `mutex_output `.

This ensures that messages from multiple threads do not interleave or become corrupted in the terminal.

---

## Thread Synchronization Mechanisms

The simulation relies heavily on POSIX threading primitives to coordinate access to shared resources and prevent race conditions.

| Primitive | Mechanism Applied | Usage |
| --- | --- | --- |
| `pthread_mutex_t` | Resource locking | Protects dongles and shared state |
| `pthread_cond_t` | CPU-efficient waiting | Suspends coders until they may proceed |

### State Broadcasting

When a coder releases its dongles, the scheduler broadcasts a condition-variable signal to wake waiting threads.

Broadcasting is also essential during shutdown. If a burnout occurs, all blocked threads must be awakened so they can detect the termination state and exit cleanly.

---

## Resources

- [GeeksforGeeks — Thread Functions in C](https://www.geeksforgeeks.org/thread-functions-in-c/)
- [GeeksforGeeks — Min-Heap Data Structure](https://www.geeksforgeeks.org/min-heap-in-c/)
- POSIX Threads documentation
- Tutorials and lectures on concurrency, scheduling, and synchronization