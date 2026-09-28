![Language: C99](https://img.shields.io/badge/Language-C_99-00599c)
![Comptatible OS: Linux, macOS](https://img.shields.io/badge/Compatible_OS-Linux%2C%20macOS-FF8C00)
[![Tests](https://img.shields.io/badge/tests-2000+%20passing-brightgreen)](https://github.com/Abblix/Oidc.Server/tree/master/Abblix.Oidc.Server.UnitTests)
[![GitHub last commit](https://img.shields.io/github/last-commit/perigoose/philosophers)](https://github.com/perigoose/philosophers/commits)
[![License: MIT](https://img.shields.io/badge/license-MIT)](LICENSE.md)

# Philosophers

## TODO

- [ ] Finish badges (with colors, links and compatible for the visually impaired)
- [ ] Finish repo
- [ ] Add license (verif si le lien du badge est bon)
- [ ] Git-filter repo pour gerter le pdf

## Description

Dijkstra's [Dining Philosophers problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem), implemented in C with threads and mutexes.

N philosophers sit around a table with N forks between them.
Each philosopher alternates between eating (requires both adjacent forks), thinking and sleeping.
They die if they don't start eating within `time_to_die` milliseconds of their last meal.
The simulation must avoid deadlocks and data races.

## Instructions

```sh
# Compile
make

# Run (times are in milliseconds)
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_meals]

# Example
./philo 5 800 200 200 7
```

## Technical notes

- 1 thread per philosopher + 1 monitor thread.
- 1 mutex per fork.
- Odd philosophers grab their left fork first, even ones their right fork first. This breaks the circular wait condition that causes deadlocks.
- Each philosopher has its own `meal_lock` mutex protecting `last_meal_at` and `meals_eaten`. The monitor reads, the philosopher writes.
- The death message is printed under both `print_lock` and `stop_lock`, ensuring no other log can appear after `died`.
- A custom `ft_usleep` checks the stop flag periodically, so philosophers exit promptly when the simulation ends.
- Philosophers wait on a `ready` flag at startup so they all begin from the same `start_at` timestamp.

## Resources

- [Youtube playlist on threads](https://www.youtube.com/watch?v=kCGaRdArSnA&list=PLGU1kcPKHMKi41Py2kqxdvqYE3M9VhCHe)
- [Oceano: threads and mutexes](https://www.youtube.com/watch?v=mvZKu0DfFLQ)
- [Oceano: philosophers project](https://www.youtube.com/watch?v=zOpzGHwJ3MU)
