#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "philo.h"

static int ft_atoi_safe(const char* str, int* out) {
    long res;
    int sign;

    if (!str || !*str) {
        return 0;
    }
    sign = 1;
    if (*str == '-') {
        sign = -1;
    }
    if (*str == '-' || *str == '+') {
        str++;
    }
    if (!*str) {
        return 0;
    }
    res = 0;
    while (*str) {
        if (*str < '0' || *str > '9') {
            return 0;
        }
        res = res * 10 + *str - '0';
        if ((sign == 1 && res > INT_MAX) || (sign == -1 && res > (long)INT_MAX + 1)) {
            return 0;
        }
        str++;
    }
    *out = (int)(sign * res);
    return 1;
}

static int validate_args_positive(int argc, int* args) {
    int i;

    i = 0;
    while (i <= 3) {
        if (args[i] <= 0) {
            fprintf(stderr, "'%d' must be strictly positive\n", args[i]);
            return 0;
        }
        i++;
    }
    if (argc == 6 && args[4] < 0) {
        fprintf(stderr, "'%d' must be positive\n", args[4]);
        return 0;
    }
    return 1;
}

int parse_args(int argc, char** argv, table_t* table) {
    int args[5];
    int i;

    if (argc != 5 && argc != 6) {
        fprintf(stderr, "Usage: <nb_philo> <ttd> <tte> <tts> [nb_meals]\n");
        return 0;
    }
    i = 0;
    while (i <= argc - 2) {
        if (!ft_atoi_safe(argv[i + 1], &args[i])) {
            fprintf(stderr, "Error: '%s' is not valid\n", argv[i + 1]);
            return 0;
        }
        i++;
    }
    if (!validate_args_positive(argc, args)) {
        return 0;
    }
    memset(table, '\0', sizeof(table_t));
    table->nb_philo = args[0];
    table->time_to_die = args[1];
    table->time_to_eat = args[2];
    table->time_to_sleep = args[3];
    table->must_eat = -1;
    if (argc == 6) {
        table->must_eat = args[4];
    }
    return 1;
}
