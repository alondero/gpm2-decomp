// MATCH: exact
extern unsigned char car_has_stalled[];
extern int car_is_stalled_on_grid;

void clear_stalled_cars()
{
    int i;

    for (i = 0; i < 39; i++) {
        car_has_stalled[i] = 0;
    }
    car_is_stalled_on_grid = 0;
}
