// MATCH: exact
// Oracle function at virtual address 0x004bbf50.

extern unsigned char DAT_005ca150;
extern unsigned char DAT_005ca154;
extern unsigned int DAT_005ca174;
extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b7430;
int FUN_0047e7f0(void);

void FUN_004bbf50(void)
{
    int local_10;
    int local_c;
    int local_8;

    local_8 = 0;
    FUN_0047e7f0();
    local_c = 0;
    *(int *)(&DAT_005ca150 + local_8 * 8) = local_c;
    for (local_10 = 0; local_10 < 0x1a; local_10 = local_10 + 1) {
        if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[local_10] * 0x1a) != local_c) {
            *(int *)(&DAT_005ca154 + local_8 * 8) = local_10 - 1;
            local_8 = local_8 + 1;
            *(int *)(&DAT_005ca150 + local_8 * 8) = local_10;
            local_c = local_c + 1;
        }
    }
    DAT_005ca174 = 0x1a;
}
