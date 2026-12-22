// MATCH: exact
// Oracle function at virtual address 0x004c0fd0.

extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb36;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38;
extern unsigned char DAT_0069eb39;
extern unsigned char DAT_0069eb3a;
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_004d1570(int param_1);

void FUN_004c0fd0(int param_1, int param_2)
{
    (&DAT_0069eb3a)[param_1 * 0xe78] = (&DAT_0069eb39)[param_1 * 0xe78];
    (&DAT_0069eb39)[param_1 * 0xe78] = (&DAT_0069eb35)[param_1 * 0xe78];
    (&DAT_0069eb35)[param_1 * 0xe78] = (unsigned char)param_2;
    (&DAT_0069eb38)[param_1 * 0xe78] = 0x10;
    (&DAT_0069eb37)[param_1 * 0xe78] = 1;
    (&DAT_0069eb36)[param_1 * 0xe78] = 3;
    if ((&DAT_0069eb35)[0 + param_1 * 0xe78] != (&DAT_0069eb39)[param_1 * 0xe78]) {
        FUN_004d1570(param_1);
    }
    FUN_00475390(param_1, 0x10, *(int *)(&DAT_0069def6 + param_2 * 0x20) * 3);
}
