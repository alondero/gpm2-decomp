// MATCH: exact
extern signed char DAT_0066d3b6;
extern signed char weather_now;

int FUN_00487130()
{
    if (DAT_0066d3b6 >= 2 || weather_now >= 2) {
        return 6;
    } else {
        return 9;
    }
}
