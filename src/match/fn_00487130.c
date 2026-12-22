// MATCH: exact
extern signed char target_weather;
extern signed char weather_now;

int FUN_00487130()
{
    if (target_weather >= 2 || weather_now >= 2) {
        return 6;
    } else {
        return 9;
    }
}
