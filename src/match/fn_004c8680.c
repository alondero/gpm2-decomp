// MATCH: exact
// Oracle function at virtual address 0x004c8680.

extern unsigned int DAT_00638ba8;
extern short DAT_0066d26a;
extern unsigned char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a0;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_006b47f4;
extern unsigned char DAT_00715f80;
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
void FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3, ...);
int FUN_004c9950(int param_1, int param_2);
void FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int rand();

void FUN_004c8680(int param_1)
{
    struct {
        int override_level;
        int not_two;
        int amount;
        int small_level;
        int session;
        int inner;
        int row;
        int candidate;
        int driver;
        int flagged;
        unsigned int value;
    } f;

    for (f.row = 0; (DAT_0066d26a | 0) > f.row; f.row = f.row + 1) {
        if (*(unsigned char *)(f.row * 0x606 + 0x514 + DAT_00638ba8) < 8) {
            f.flagged = 0;
            f.driver = (int)*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8);
            f.session = (unsigned int)(unsigned char)(&DAT_006adb22)[*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
            if ((DAT_0069cefc & *(unsigned short *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4))) != 0) {
                f.flagged = 1;
            }
            for (f.inner = 0; f.inner < 0x10; f.inner = f.inner + 1) {
                if (f.inner >= 10) {
                    f.candidate = f.inner + 1;
                }
                else {
                    f.candidate = f.inner;
                }
                FUN_0045b630(f.driver, f.session, f.candidate, 0, &f.value);
                if ((unsigned char)(&DAT_00715f80)[f.candidate] - 1 == f.value) {
                    f.value = FUN_004c9950(f.driver, f.candidate);
                }
                if ((int)*(char *)((int)&DAT_0069ced4 + f.candidate) < (int)f.value) {
                    f.flagged = 1;
                }
            }
            if (f.flagged != 0) {
                (&DAT_0069f2a0)[f.driver * 0xe78]++;
                f.value = (unsigned int)(unsigned char)(&DAT_0069f2a0)[f.driver * 0xe78];
                if (((((int)((0x13 - (unsigned int)(unsigned char)(&DAT_0069f2a6)[f.driver * 0xe78]) * rand()) / 0x7fff < (int)f.value) ||
                    ((DAT_0069cefc & (*(unsigned short *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) & 4 | 0x40)) != 0)) ||
                    (*(short *)(&DAT_006b47f4 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) < DAT_0069cefa)) &&
                    (*(unsigned char *)(f.driver + param_1) == 0)) {
                    f.amount = 0;
                    f.small_level = 0;
                    f.not_two = 0;
                    f.override_level = 0;
                    if ((f.value == 3) || (f.value == 4)) {
                        f.amount = f.value * 10000;
                    }
                    else if (4 < (int)f.value) {
                        f.amount = f.value * 100000;
                    }
                    if (f.value == 2) {
                        f.small_level = 1;
                        f.override_level = 2;
                    }
                    else if ((int)f.value >= 5) {
                        f.small_level = 2;
                        f.override_level = 2;
                    }
                    if ((rand() * 10) / 0x7fff > 5) {
                        f.override_level = 1;
                    }
                    if (f.value != 2) {
                        f.not_two = 1;
                    }
                    FUN_004c3c40(2, f.driver, 1, 2, f.session, f.value, f.amount, f.small_level, f.not_two, f.row, 0xffffffff);
                    if (((DAT_0069eb24 & 7) == 0) && ((&DAT_0069eb3b)[f.driver * 0xe78] == 0)) {
                        FUN_004e59b0(0x10, f.driver, ((rand() * 10) / 0x7fff) << 2);
                    }
                    *(unsigned char *)(f.driver + param_1) = 1;
                }
                else {
                    *(unsigned char *)(f.driver + param_1) = 0;
                }
            }
        }
    }
}
