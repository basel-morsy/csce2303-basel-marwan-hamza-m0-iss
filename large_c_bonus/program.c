
// Runtime code - not included in the 300-line count

__asm__(
    ".section .vectors,\"a\"\n"
    ".word 0x20040000\n"
    ".word _start\n"
    ".text\n"
    ".thumb\n"
    ".global _start\n"
    ".thumb_func\n"
    "_start:\n"
    "bl main\n"
    "svc #0x00\n"
    "stop:\n"
    "b stop\n"
);

void put_char(int character)
{
    register int r0 __asm__("r0") = character;

    __asm__ volatile(
        "svc #0x10"
        : "+r"(r0)
        :
        : "memory", "cc"
    );
}

void print_text(const char *text)
{
    while (*text != '\0')
    {
        put_char(*text);
        text++;
    }
}

void print_int(int number)
{
    unsigned int value;
    unsigned int digit;
    int started = 0;

    static const unsigned int places[10] = {
        1000000000u,
        100000000u,
        10000000u,
        1000000u,
        100000u,
        10000u,
        1000u,
        100u,
        10u,
        1u
    };

    if (number < 0)
    {
        put_char('-');
        value = 0u - (unsigned int)number;
    }
    else
    {
        value = (unsigned int)number;
    }

    for (int i = 0; i < 10; i++)
    {
        digit = 0;

        while (value >= places[i])
        {
            value = value - places[i];
            digit++;
        }

        if (digit != 0 || started || i == 9)
        {
            put_char('0' + digit);
            started = 1;
        }
    }
}

// End of runtime code

// Start of C program

#define SIZE 10

void initializeArray(int arr[])
{
    arr[0] = 5;
    arr[1] = -3;
    arr[2] = 8;
    arr[3] = 0;
    arr[4] = 12;
    arr[5] = -7;
    arr[6] = 4;
    arr[7] = 9;
    arr[8] = 2;
    arr[9] = -1;
}

int findSum(int arr[], int n)
{
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum = sum + arr[i];
    }

    return sum;
}

int findMax(int arr[], int n)
{
    int max = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    return max;
}

int findMin(int arr[], int n)
{
    int min = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    return min;
}

int countPositive(int arr[], int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] > 0)
        {
            count++;
        }
    }

    return count;
}

int countNegative(int arr[], int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] < 0)
        {
            count++;
        }
    }

    return count;
}

int countZero(int arr[], int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] == 0)
        {
            count++;
        }
    }

    return count;
}

int countEven(int arr[], int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if ((arr[i] & 1) == 0)
        {
            count++;
        }
    }

    return count;
}

int countOdd(int arr[], int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if ((arr[i] & 1) != 0)
        {
            count++;
        }
    }

    return count;
}

int sumPositive(int arr[], int n)
{
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] > 0)
        {
            sum = sum + arr[i];
        }
    }

    return sum;
}

int sumNegative(int arr[], int n)
{
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] < 0)
        {
            sum = sum + arr[i];
        }
    }

    return sum;
}

int linearSearch(int arr[], int n, int value)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == value)
        {
            return i;
        }
    }

    return -1;
}

int countOccurrences(int arr[], int n, int value)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] == value)
        {
            count++;
        }
    }

    return count;
}

void copyArray(int source[], int destination[], int n)
{
    for (int i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

void incrementArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = arr[i] + 1;
    }
}

void decrementArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = arr[i] - 1;
    }
}

void negateArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = -arr[i];
    }
}

void fillArray(int arr[], int n, int value)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = value;
    }
}

void doubleArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = arr[i] + arr[i];
    }
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        print_int(arr[i]);
        print_text(" ");
    }

    print_text("\n");
}

int checkResult(const char *name, int actual, int expected)
{
    print_text(name);
    print_text(": ");
    print_int(actual);

    if (actual == expected)
    {
        print_text(" PASS\n");
        return 1;
    }

    print_text(" FAIL\n");
    return 0;
}

int main(void)
{
    int arr[SIZE];
    int copy[SIZE];
    int passed = 0;
    int total = 0;

    initializeArray(arr);

    print_text("INTEGER ARRAY ANALYZER\n\n");

    print_text("Original array:\n");
    printArray(arr, SIZE);

    print_text("\nArray statistics:\n");

    passed += checkResult("Sum", findSum(arr, SIZE), 29);
    total++;

    passed += checkResult("Maximum", findMax(arr, SIZE), 12);
    total++;

    passed += checkResult("Minimum", findMin(arr, SIZE), -7);
    total++;

    passed += checkResult("Positive", countPositive(arr, SIZE), 6);
    total++;

    passed += checkResult("Negative", countNegative(arr, SIZE), 3);
    total++;

    passed += checkResult("Zero", countZero(arr, SIZE), 1);
    total++;

    passed += checkResult("Even", countEven(arr, SIZE), 5);
    total++;

    passed += checkResult("Odd", countOdd(arr, SIZE), 5);
    total++;

    passed += checkResult("Positive sum", sumPositive(arr, SIZE), 40);
    total++;

    passed += checkResult("Negative sum", sumNegative(arr, SIZE), -11);
    total++;

    print_text("\nSearching:\n");

    passed += checkResult("Index of 8", linearSearch(arr, SIZE, 8), 2);
    total++;

    passed += checkResult("Index of 100", linearSearch(arr, SIZE, 100), -1);
    total++;

    passed += checkResult("Occurrences of 5", countOccurrences(arr, SIZE, 5), 1);
    total++;

    print_text("\nCopying array:\n");

    copyArray(arr, copy, SIZE);
    printArray(copy, SIZE);
    passed += checkResult("Copied sum", findSum(copy, SIZE), 29);
    total++;

    print_text("\nIncrementing array:\n");

    incrementArray(copy, SIZE);
    printArray(copy, SIZE);

    passed += checkResult("Incremented sum", findSum(copy, SIZE), 39);
    total++;

    print_text("\nDecrementing array:\n");

    decrementArray(copy, SIZE);
    printArray(copy, SIZE);

    passed += checkResult("Decremented sum", findSum(copy, SIZE), 29);
    total++;

    print_text("\nDoubling array:\n");

    copyArray(arr, copy, SIZE);
    doubleArray(copy, SIZE);
    printArray(copy, SIZE);

    passed += checkResult("Doubled sum", findSum(copy, SIZE), 58);
    total++;

    print_text("\nNegating array:\n");

    copyArray(arr, copy, SIZE);
    negateArray(copy, SIZE);
    printArray(copy, SIZE);

    passed += checkResult("Negated sum", findSum(copy, SIZE), -29);
    total++;

    print_text("\nFilling array:\n");

    fillArray(copy, SIZE, 3);
    printArray(copy, SIZE);

    passed += checkResult("Filled sum", findSum(copy, SIZE), 30);
    total++;

    passed += checkResult("Occurrences of 3", countOccurrences(copy, SIZE, 3), 10);
    total++;

    print_text("\nOriginal array after all operations:\n");

    printArray(arr, SIZE);

    passed += checkResult("Original sum", findSum(arr, SIZE), 29);
    total++;

    print_text("\nTests passed: ");
    print_int(passed);
    print_text(" / ");
    print_int(total);
    print_text("\n");

    if (passed == total)
    {
        print_text("ALL TESTS PASSED\n");
        return 0;
    }

    print_text("SOME TESTS FAILED\n");
    return 1;
}
