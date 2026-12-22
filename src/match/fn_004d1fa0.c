// MATCH: exact
// Oracle function at virtual address 0x004d1fa0.

extern unsigned char DAT_005c9570;
extern unsigned char DAT_0069f16c;

void FUN_004d1fa0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0; local_c < 0x13; local_c = local_c + 1) {
        for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
            *(unsigned int *)(&DAT_005c9570 + local_c * 0x68 + local_8 * 4) =
                (unsigned int)(unsigned char)(&DAT_0069f16c)[local_8 + local_c * 0x10];
        }
    }
}
