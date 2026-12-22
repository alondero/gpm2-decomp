// MATCH: exact
extern unsigned char car_has_stalled[];
extern int DAT_0054dfb0;

void clear_stalled_cars()
{
    int i;

    for (i = 0; i < 39; i++) {
        car_has_stalled[i] = 0;
    }
    DAT_0054dfb0 = 0;
}
