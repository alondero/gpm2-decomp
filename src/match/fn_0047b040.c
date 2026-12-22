// MATCH: exact
// Oracle function at virtual address 0x0047b040.

extern char DAT_0069ed04;
int FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
unsigned int FUN_0047e590(int param_1, int param_2, int param_3);

unsigned int FUN_0047b040(int param_1, int param_2, unsigned int param_3, int param_4, int param_5)
{
    int offer;

    (&DAT_0069ed04)[param_2 * 0xe78 + param_1]++;
    if (FUN_0047e350(param_2, param_1, 0x10) == 0) {
        return 0;
    }
    offer = FUN_0047e590(param_2, param_1, param_3);
    if (param_4 / param_5 <= offer >> 4) {
        FUN_0047b0f0(param_1, param_2, param_3, param_4, param_5);
        return 1;
    }
    else {
        return 0;
    }
}
