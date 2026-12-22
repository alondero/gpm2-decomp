// MATCH: exact
// Oracle function at virtual address 0x0047e7f0.

extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b742c;
extern unsigned int DAT_006b7430;

void FUN_0047e7f0(void)
{
    struct {
        int local_18;
        int local_14;
        int local_10;
        unsigned int uVar1;
        int local_8;
    } s;

    s.local_8 = 0x19;
    for (s.local_10 = 0; s.local_10 < 0x1a; s.local_10 = s.local_10 + 1) {
        (&DAT_006b7430)[s.local_10] = s.local_10;
    }
    for (s.local_14 = 4; s.local_14 >= 0; s.local_14 = s.local_14 - 1) {
        for (s.local_10 = 0x19; s.local_10 >= 0; s.local_10 = s.local_10 - 1) {
            if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[s.local_10] * 0x1a) == s.local_14) {
                s.uVar1 = (&DAT_006b7430)[s.local_10];
                for (s.local_18 = s.local_10 + 1; s.local_8 >= (s.local_18 + 0); s.local_18 = s.local_18 + 1) {
                    (&DAT_006b742c)[s.local_18] = (&DAT_006b7430)[s.local_18];
                }
                (&DAT_006b7430)[s.local_8] = s.uVar1;
                s.local_8 = s.local_8 - 1;
            }
        }
    }
}
