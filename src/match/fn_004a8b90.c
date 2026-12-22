// MATCH: exact
// Oracle function at virtual address 0x004a8b90.

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a1;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004488d0(void);
int FUN_004a3d80(void);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
int FUN_004c3c10(void);
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004c3d30(void);
int FUN_004c9870(int param_1, int param_2);

void FUN_004a8b90(void)
{
    struct {
        int local_18;
        unsigned int local_14;
        int local_10;
        unsigned int local_c;
        int local_8;
    } s;

    s.local_10 = 0;
    s.local_18 = 0;
    s.local_c = 0;
    s.local_8 = 1;
    s.local_14 = 0;
    FUN_004c3c10();
    for (; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        if ((&DAT_0069f2a1)[s.local_10 * 0xe78] == 0) {
            for (s.local_18 = 0; s.local_18 < 3; s.local_18 = s.local_18 + 1) {
                if (FUN_004a8dd0(s.local_10, s.local_18, &s.local_14) == 0) {
                    if (FUN_004417d0(s.local_10, s.local_18) != 0) {
                        FUN_004c3c40(10, s.local_10, 2, 10, s.local_18, s.local_14, 0xffffffff);
                        if ((&DAT_0069eb3b)[s.local_10 * 0xe78] == 1) {
                            s.local_8 = 0;
                        }
                        else {
                            FUN_004c9870(s.local_10, s.local_18);
                        }
                    }
                }
            }
        }
    }
    if (s.local_8 != 0) {
        FUN_004488d0();
        DAT_0069c994 = 0;
        FUN_004a3d80();
    }
    else {
        FUN_004c3d30();
    }
}
