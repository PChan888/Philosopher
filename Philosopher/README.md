*This project has been created as part of the 42 curriculum by kai.*

# Philosophers

## Description

A solution to the classic dining philosophers problem. Philosophers sit at a
round table, each with one fork between neighbours (as many forks as
philosophers). A philosopher needs **two** forks to eat, then sleeps, then
thinks. The program simulates this with **one thread per philosopher** and
must avoid deadlocks and data races, stop when a philosopher starves, and
print every state change with a timestamp.

## Build

```bash
make          # builds ./philo (-Wall -Wextra -Werror -pthread)
make clean    # removes object files
make fclean   # removes object files and the binary
make re       # fclean + all
```

## Usage

```bash
./philo nb_philos time_to_die time_to_eat time_to_sleep [nb_meals]
```

| Argument | Meaning |
|---|---|
| `nb_philos` | Number of philosophers (and forks), 1 to 200 |
| `time_to_die` | ms a philosopher can go without starting a meal before dying |
| `time_to_eat` | ms spent eating (holding two forks) |
| `time_to_sleep` | ms spent sleeping |
| `nb_meals` (optional) | Simulation ends once every philosopher has eaten this many times |

All values must be whole numbers from 1 to 2147483647. Zero, negative,
non-numeric or too-large values print an error and exit with status 1.

### Output

```
<timestamp_ms> <philosopher_id> has taken a fork
<timestamp_ms> <philosopher_id> is eating
<timestamp_ms> <philosopher_id> is sleeping
<timestamp_ms> <philosopher_id> is thinking
<timestamp_ms> <philosopher_id> died
```

No message is printed after a death.

### Examples

```bash
./philo 1 800 200 200       # one fork only: dies at about 800 ms
./philo 5 800 200 200       # nobody should die
./philo 4 410 200 200       # nobody should die
./philo 4 310 200 100       # a philosopher should die (at about 310 ms)
./philo 5 800 200 200 7     # stops once everyone has eaten 7 times
```

## Files

| File | Role |
|---|---|
| `philo.h` | Structs (`t_data`, `t_philo`) and prototypes |
| `main.c` | Argument checks, thread creation and joining |
| `init.c` | Allocation and initialisation of mutexes and philosophers, cleanup |
| `routine.c` | Philosopher life cycle: take forks, eat, sleep, think |
| `monitor.c` | Watcher in the main thread: detects death and meal goal |
| `utils.c` | `ft_atol`, time in ms, interruptible sleep, locked printing |

## How it works

- **Threads:** one per philosopher. The main thread acts as the monitor.
- **Forks:** one mutex per fork. Even-numbered philosophers pick up their
  right fork first, odd-numbered ones their left fork first. This breaks the
  circular wait, so the table cannot deadlock. Even-numbered philosophers
  also wait `time_to_eat / 2` before starting so the table does not all
  reach for forks at once.
- **One philosopher:** takes the single fork, cannot eat, and dies at
  `time_to_die`.
- **Shared data:** protected by three mutexes. `print_lock` keeps output
  lines intact, `meal_lock` guards each philosopher's last-meal time and
  meal count, and `stop_lock` guards the "simulation over" flag.
- **Monitor:** loops over all philosophers about every 0.5 ms. If
  `now - last_meal > time_to_die` it sets the stop flag and prints the
  death. It also stops the simulation once everyone has reached `nb_meals`.
- **`ft_usleep`:** sleeps in 200 microsecond steps and checks the stop flag,
  so threads exit quickly when the simulation ends.
- **Cleanup:** all threads are joined, mutexes destroyed and memory freed
  before exit.

## Testing

Checked with norminette, `-Wall -Wextra -Werror`, Valgrind (no leaks or
errors) and ThreadSanitizer (no data race reports). Passing cases include
`1 800 200 200`, `5 800 200 200`, `4 410 200 200`, `2 800 200 200`,
`199 800 200 200` and meal-count runs, plus `4 310 200 100` dying correctly.

Known limitation: with an odd number of philosophers and very tight timing
(for example `3 610 200 200` or `5 610 200 100`), a philosopher can starve,
because there is no extra "thinking" delay to keep the meal order fair.
Comfortable timings such as `5 800 200 200` are fine.

## Resources

- `man pthread_create`, `pthread_mutex_lock`, `gettimeofday`, `usleep`
- Dining philosophers problem (Dijkstra) and the 42 subject PDF
- AI for questioning and understanding.

## AI usage

I used Claude (Anthropic) as an assistant on this project. It wrote the
first version of the code (a frame work with several errors) and I took it from
there. Claude's part:

- **Norm:** reformatting to pass `norminette` (tabs, spacing, declaration
  and prototype alignment).
- **Proofreading:** pointing out mistakes and mismatched names between files
  (`philos`/`philo`, `meal_eaten`/`meals_eaten`, `init_fork`/`init_forks`,
  `free_fork`/`free_forks`), and running test cases, Valgrind and
  ThreadSanitizer.
- **This README:** drafted by Claude, then edited by me.

My part:

- Fixed and reworked the code so I understand it and it is mine. The
  initialisation and freeing in `init.c` were broken, so I fixed them,
  including the lock-ready flags (`print_ready`, `meal_ready`,
  `stop_ready`) so `free_data` only destroys mutexes that were created.
- Fixed the algorithm.
- Changed `ft_atol` to use `INT_MAX` for the overflow check.
- Tested other ideas (such as a smarter thinking delay) and removed them
  where they did not help.
- Tested the final program myself.

I learned how to work effectively with AI on this project, mainly by
finding the balance between learning from it and relying on it too much.
I also learned how to use mutexes 

On the technical side, I learned why shared data needs mutexes, how
deadlock happens and how the fork order avoids it.
