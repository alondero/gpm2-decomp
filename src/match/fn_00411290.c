// MATCH: exact
// Oracle function at virtual address 0x00411290.

extern short past_driver_points[];

int winning_driver_points(int place)
{
    return past_driver_points[place];
}
