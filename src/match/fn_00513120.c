// MATCH: exact
extern unsigned short DAT_0066e508;
void FUN_00511b00();

void FUN_00513120(int first, int second)
{
    int pp;

    pp = first * 2 + 1;
    if (second == 0) {
        pp++;
    }
    if ((DAT_0066e508 & 0x100) != 0) {
        FUN_00511b00(pp);
    }
}
