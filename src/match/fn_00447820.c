// MATCH: exact
// Oracle function at virtual address 0x00447820.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb3e;
extern unsigned char DAT_0069eb3f;
extern unsigned char DAT_0069eb40;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f98a;
unsigned int FUN_004f0f30(int param_1, int param_2);

void FUN_00447820(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (((&DAT_0069eb3b)[local_8 * 0xe78] == 0) || ((&DAT_0069f98a)[local_8 * 0xe78] == 0)) {
            (&DAT_0069eb3c)[local_8 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[local_8 * 0xe78] >> 1);
            (&DAT_0069eb3e)[local_8 * 0xe78] = 0x10;
            (&DAT_0069eb3f)[local_8 * 0xe78] = (&DAT_0069eb3e)[local_8 * 0xe78];
            *(unsigned int *)(&DAT_0069eb40 + local_8 * 0xe78) = FUN_004f0f30((&DAT_0069eb3c)[local_8 * 0xe78], (&DAT_0069eb3e)[local_8 * 0xe78]);
        }
    }
}
