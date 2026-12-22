// MATCH: exact
// Oracle function at virtual address 0x0046eeb0.

void clear_car_report();

void FUN_0046eeb0(int team)
{
    int i;

    for (i = 0; i < 3; i = i + 1) {
        clear_car_report(team, i);
    }
}
