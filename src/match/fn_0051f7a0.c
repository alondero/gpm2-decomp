// MATCH: exact
extern unsigned char car_has_stalled[];
extern int DAT_0054dfb0;

void FUN_0051f7a0()
{
    int i;

    for (i = 0; i < 39; i++) {
        car_has_stalled[i] = 0;
    }
    DAT_0054dfb0 = 0;
}
