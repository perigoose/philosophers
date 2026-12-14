#include "philo.h"

int main(int argc, char** argv) {
    table_t table;

    if (!parse_args(argc, argv, &table)) {
        return 1;
    }
    if (table.must_eat == 0) {
        return 0;
    }
    if (!init_simulation(&table)) {
        cleanup(&table);
        return 1;
    }
    if (!run_simulation(&table)) {
        cleanup(&table);
        return 1;
    }
    cleanup(&table);
    return 0;
}
