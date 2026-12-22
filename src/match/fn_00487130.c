// MATCH: exact
extern signed char target_weather;
extern signed char weather_now;

int compound_for_weather()
{
    if (target_weather >= 2 || weather_now >= 2) {
        return 6;
    } else {
        return 9;
    }
}
