// MATCH: exact
extern int DAT_0057b2ee;
int FUN_00506c40();

void FUN_00533ba0(int value)
{
    int pp;
    int mm;

    if (DAT_0057b2ee != 0) {
        mm = 10;
        pp = value;
        FUN_00506c40(0x1d, 0, 0xfb, 0, &mm, 8);
    }
}
