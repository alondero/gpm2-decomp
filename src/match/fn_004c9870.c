// MATCH: exact
// Oracle function at virtual address 0x004c9870.

extern unsigned short DAT_0069cefc;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_006b4794;

void FUN_004c9870(int param_1, int param_2)
{
    int local_8;

    *(unsigned short *)(&DAT_006b4794 + param_2 * 0x90 + param_1 * 0x1b0) = 0;
    for (local_8 = 0; local_8 < 9; local_8 = local_8 + 1) {
        if (((1 << local_8) & DAT_0069cefc) == 0) {
            if ((&DAT_0069f050)[param_1 * 0xe78 + local_8] > 0) {
                *(unsigned short *)(&DAT_006b4794 + param_2 * 0x90 + param_1 * 0x1b0) =
                    *(unsigned short *)(&DAT_006b4794 + param_2 * 0x90 + param_1 * 0x1b0) |
                    (1 << local_8);
            }
        }
    }
}
