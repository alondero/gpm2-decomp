// MATCH: exact
// Oracle function at virtual address 0x00528050.

extern int car_out_count;

int cars_out_waiting()
{
    return car_out_count;
}
