// MATCH: exact
// Oracle function at virtual address 0x004ce040.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ed20;
extern short DAT_006ac454;
extern unsigned char DAT_006b2e32;
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
int FUN_0047e590(int param_1, int param_2, int param_3);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);

void FUN_004ce040(void)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int iVar1;
    } s;

    for (s.local_14 = 0; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
        if ((&DAT_0069eb3b)[s.local_14 * 0xe78] == 1) {
            for (s.local_c = 0; s.local_c < 0x1a; s.local_c = s.local_c + 1) {
                if (*(short *)(&DAT_006b2e32 + s.local_c * 0x1a) == DAT_006ac454) {
                    if (FUN_0047e350(s.local_14, s.local_c, 1) == 1) {
                        for (s.local_10 = 0; s.local_10 < 0x16; s.local_10 = s.local_10 + 1) {
                            if ((&DAT_0069ed20)[s.local_14 * 0xe78 + s.local_10] == 0xff) {
                                s.iVar1 = FUN_0047e590(s.local_14, s.local_c, s.local_10) / 0x14;
                                s.iVar1 = s.iVar1 * 1000;
                                s.iVar1 = s.iVar1 / 1000;
                                if (1000 < s.iVar1) {
                                    FUN_004de2e0(s.local_14, 0, 4, 0, s.local_c, s.local_10, s.iVar1, 1, 0xffffffff);
                                    s.local_10 = 0x1e;
                                    s.local_c = 0x1a;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
