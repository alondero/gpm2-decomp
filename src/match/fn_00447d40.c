// MATCH: exact
// Oracle function at virtual address 0x00447d40.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eb51;
extern unsigned char DAT_0069eb52;
extern unsigned char DAT_0069eb54;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f98a;
unsigned int FUN_004f2d30(int param_1, int param_2);

void FUN_00447d40(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (((&DAT_0069eb3b)[local_8 * 0xe78] == 0) || ((&DAT_0069f98a)[local_8 * 0xe78] == 0)) {
            (&DAT_0069eb50)[local_8 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[local_8 * 0xe78] >> 1);
            (&DAT_0069eb51)[local_8 * 0xe78] = 0x10;
            (&DAT_0069eb52)[local_8 * 0xe78] = (&DAT_0069eb51)[local_8 * 0xe78];
            *(unsigned int *)(&DAT_0069eb54 + local_8 * 0xe78) = FUN_004f2d30((&DAT_0069eb50)[local_8 * 0xe78], 0x10);
        }
    }
}
