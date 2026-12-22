// MATCH: exact
int pit_time_to_ticks(int value)
{
    return value / 300 + 0x96;
}
