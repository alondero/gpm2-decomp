// MATCH: exact
// Oracle function at virtual address 0x0047e7f0.

extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b742c;
extern unsigned int DAT_006b7430;

void FUN_0047e7f0(void)
{
    struct {
        int i;
        int j;
        int k;
        unsigned int uVar1;
        int local_8;
    } s;

    s.local_8 = 0x19;
    for (s.k = 0; s.k < 0x1a; s.k = s.k + 1) {
        (&DAT_006b7430)[s.k] = s.k;
    }
    for (s.j = 4; s.j >= 0; s.j = s.j - 1) {
        for (s.k = 0x19; s.k >= 0; s.k = s.k - 1) {
            if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[s.k] * 0x1a) == s.j) {
                s.uVar1 = (&DAT_006b7430)[s.k];
                for (s.i = s.k + 1; s.local_8 >= (s.i + 0); s.i = s.i + 1) {
                    (&DAT_006b742c)[s.i] = (&DAT_006b7430)[s.i];
                }
                (&DAT_006b7430)[s.local_8] = s.uVar1;
                s.local_8 = s.local_8 - 1;
            }
        }
    }
}
