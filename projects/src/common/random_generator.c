#include <stdlib.h>

#include "../../include/common/random_generator.h"

long generate_next_number(long current)
{
    return current + (rand() % 100 + 1);
}
