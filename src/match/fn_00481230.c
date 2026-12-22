// MATCH: exact
// Oracle function at virtual address 0x00481230.

int draw_weather_button();

void refresh_weather_button(int flags)
{
    draw_weather_button(1, flags);
}
