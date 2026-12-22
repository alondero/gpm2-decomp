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
    int i;
    int this_count;
    int count;

    count = 0;
    FUN_0047e7f0();
    this_count = 0;
    *(int *)(&DAT_005ca150 + count * 8) = this_count;
    for (i = 0; i < 0x1a; i = i + 1) {
        if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[i] * 0x1a) != this_count) {
            *(int *)(&DAT_005ca154 + count * 8) = i - 1;
            count = count + 1;
            *(int *)(&DAT_005ca150 + count * 8) = i;
            this_count = this_count + 1;
        }
    }
    DAT_005ca174 = 0x1a;
}
