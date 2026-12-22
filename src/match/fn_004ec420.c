// MATCH: exact
// Oracle function at virtual address 0x004ec420.

extern unsigned char DAT_005b0b10;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb52;
extern unsigned char DAT_006adb5a;
unsigned int FUN_00511610(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004ec420(void)
{
    int local_1dc;
    unsigned char abStack_1d8 [464];
    int local_8;

    DAT_0069c994 = 0;
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        abStack_1d8[local_8 * 6] = (unsigned char)local_8;
        *(unsigned int *)((int)&local_1dc + local_8 * 6) =
            0xffffff - (unsigned int)*(unsigned short *)(&DAT_006adb5a + local_8 * 0xae);
        if ((&DAT_006adb52)[local_8 * 0xae] != 0) {
            *(int *)((int)&local_1dc + local_8 * 6) =
                *(int *)((int)&local_1dc + local_8 * 6) - 0x14;
            DAT_0069c994 = DAT_0069c994 + 1;
        }
    }
    qsort(&local_1dc, 0x4e, 6, FUN_00511610);
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        *(unsigned char **)(&DAT_005b0b10 + local_8 * 4) =
            &DAT_006adb20 + (unsigned int)abStack_1d8[local_8 * 6] * 0xae;
    }
}
