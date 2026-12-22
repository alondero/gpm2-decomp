// MATCH: exact
// Oracle function at virtual address 0x004bbd30.

extern char DAT_005ca150;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern short DAT_006dc7e0;
extern short DAT_00716120;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1, int *param_2, int *param_3);
int rand();

void FUN_004bbd30(void)
{
    struct {
        int choice;
        int vals[7];
    } s;

    s.vals[6] = 0xc;
    s.vals[5] = 0;
    s.vals[0] = 3;
    s.vals[1] = 4;
    s.vals[2] = 5;
    s.vals[3] = 0x14;
    s.vals[4] = 0x15;
    if ((DAT_00716120 == 0x7cc) && (DAT_0069eb24 < 3)) {
    }
    else {
        FUN_004bbf50();
        for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
            if ((&DAT_0069eb3b)[DAT_006dc7e0 * 0xe78] == 0) {
                FUN_004bbff0((int)DAT_006dc7e0, s.vals + 5, s.vals + 6);
                s.choice = s.vals[(rand() * 5) / 0x7fff];
                if ((unsigned char)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.choice] == 0xff) {
                    (&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.choice] =
                        (char)(*(int *)(&DAT_005ca150 + s.vals[5] * 8) +
                        ((rand() * s.vals[6]) / 0x7fff));
                    ((unsigned int *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.choice] = 0;
                    (&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.choice] =
                        (unsigned char)(DAT_0069cf0c - DAT_0069eb24) + 1;
                    (&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.choice] =
                        (unsigned char)(DAT_0069cf0c - DAT_0069eb24) + 1;
                    (&DAT_0069edf2)[DAT_006dc7e0 * 0xe78 + s.choice] = 0;
                }
            }
        }
    }
}
