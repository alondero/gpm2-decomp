// MATCH: exact
// Oracle function at virtual address 0x0047c780.

extern char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern char DAT_0069f29c;
extern char DAT_0069f2a8;
extern short DAT_006dc7e0;
extern char DAT_007181f0;
extern char DAT_00718258;
extern unsigned char DAT_00718480;
int FUN_0047de60(int param_1, int param_2);

void FUN_0047c780(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        (&DAT_00680380)[local_8] = 1;
        if ((((&DAT_00718480)[local_8] & 4) != 0) &&
            ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] == 0xff)) {
            if ((0x10 - (unsigned char)(&DAT_0069f2a8)[DAT_006dc7e0 * 0xe78] <=
                *(unsigned int *)(&DAT_007181f0 + local_8 * 4)) ||
                ((unsigned int)(unsigned char)(&DAT_0069f2a8)[DAT_006dc7e0 * 0xe78] + (unsigned int)(unsigned char)(&DAT_00718258)[local_8] +
                0xb > *(unsigned int *)(&DAT_0069f29c + DAT_006dc7e0 * 0xe78)) ||
                (FUN_0047de60((int)DAT_006dc7e0, local_8) == 1)) {
                (&DAT_00680380)[local_8] = 0;
            }
        }
    }
}
