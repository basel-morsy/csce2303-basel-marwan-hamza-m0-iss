#include <stdint.h>

uint64_t sum64(const uint64_t arr[], int n)
{
    uint64_t sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}