// MATCH: exact
// Oracle function at virtual address 0x00447990.

extern unsigned char DAT_0069df02;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4a;
extern unsigned char DAT_0069eb4b;
extern unsigned char DAT_0069eb4c;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f98a;
unsigned int FUN_004f1b20(int param_1, int param_2);

void FUN_00447990(void)
{
    int local_20;
    int local_1c [5];
    int local_8;

    local_1c[0] = 0;
    local_1c[1] = 0;
    local_1c[2] = 0;
    local_1c[3] = 0;
    local_1c[4] = 0;
    for (local_20 = 0; local_20 < 0xd; local_20 = local_20 + 1) {
        if (((&DAT_0069eb3b)[local_20 * 0xe78] == 0) || ((&DAT_0069f98a)[local_20 * 0xe78] == 0))
        {
            local_8 = (int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[local_20 * 0xe78] >> 1;
            while (local_1c[local_8] >= 4) {
                if (local_8 == 4) {
                    local_8 = 0;
                }
                else {
                    local_8 = local_8 + 1;
                }
            }
            if ((&DAT_0069eb35)[local_20 * 0xe78] != 16) {
                (&DAT_0069eb48)[local_20 * 0xe78] =
                    (&DAT_0069df02)[(unsigned int)(unsigned char)(&DAT_0069eb35)[local_20 * 0xe78] * 0x20];
            }
            else {
                (&DAT_0069eb48)[local_20 * 0xe78] = (unsigned char)local_8;
            }
            (&DAT_0069eb4b)[local_20 * 0xe78] = 0x10;
            (&DAT_0069eb4a)[local_20 * 0xe78] = (&DAT_0069eb4b)[local_20 * 0xe78];
            *(unsigned int *)(&DAT_0069eb4c + local_20 * 0xe78) = FUN_004f1b20((&DAT_0069eb48)[local_20 * 0xe78], (&DAT_0069eb4a)[local_20 * 0xe78]);
            local_1c[local_8] = local_1c[local_8] + 1;
        }
    }
}
