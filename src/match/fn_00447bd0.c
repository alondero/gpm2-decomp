// MATCH: exact
// Oracle function at virtual address 0x00447bd0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f970;
extern unsigned char DAT_0069f971;
extern unsigned char DAT_0069f972;
extern unsigned char DAT_0069f98a;
unsigned int FUN_004f2010(int param_1, int param_2);

void FUN_00447bd0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (((&DAT_0069eb3b)[local_8 * 0xe78] == 0) || ((&DAT_0069f98a)[local_8 * 0xe78] == 0)) {
            (&DAT_0069eb44)[local_8 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[local_8 * 0xe78] >> 1);
            (&DAT_0069f970)[local_8 * 0xe78] = 0x10;
            (&DAT_0069f971)[local_8 * 0xe78] = (&DAT_0069f970)[local_8 * 0xe78];
            *(unsigned int *)(&DAT_0069f972 + local_8 * 0xe78) = FUN_004f2010((&DAT_0069eb44)[local_8 * 0xe78], (&DAT_0069f970)[local_8 * 0xe78]);
        }
    }
}
