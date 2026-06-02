#include "../../include/common/odd.h"

int is_odd(long number)
{
    if (number < 2)
    {
        return 0;
    }

    for (long i = 2; i * i <= number; i++)
    {
        if (number % i == 0)
        {
            return 0;
        }
    }

    return 1;
}
