// MATCH: exact
// Oracle function at virtual address 0x004d1d60.

extern signed char weather_now;

int FUN_004d1d60(int arg)
{
    int value;

    value = arg;
    if (weather_now >= 2)
    {
        if (value < 1)
        {
            ++value;
        }
    }
    return value;
}
