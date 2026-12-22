// MATCH: exact
// Oracle function at virtual address 0x004bedf0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006b47fa;
extern unsigned char DAT_006b488a;
extern unsigned char DAT_006b491a;
extern unsigned char DAT_00715f80;
int FUN_00430bb0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_004c3bb0(unsigned int param_1);
int FUN_004c9230(int param_1, int param_2);
int FUN_004c95b0(void);
unsigned char * FUN_004c9950(int param_1, int param_2);
int FUN_004c99d0(void);
int FUN_004c9d00(unsigned char *param_1);
int memset();
int rand();

void FUN_004bedf0(void)
{
    struct {
        int random_rear;
        int random_front;
        int outer;
        int random_row;
        unsigned char car;
        unsigned char car_padding[3];
        unsigned char *cursor;
        int position;
        int dead[9];
        unsigned char input[16];
        int selector;
        int count;
        unsigned char flags[16];
    } f;

    f.cursor = f.input;
    f.dead[0] = 3;
    f.dead[1] = 4;
    f.dead[2] = -1;
    f.dead[3] = -1;
    f.dead[4] = -1;
    f.dead[5] = -1;
    f.dead[6] = -1;
    f.dead[7] = -1;
    f.dead[8] = -1;
    memset(f.flags, 0, 0xd);
    f.count = FUN_004c9d00(f.cursor);
    for (f.outer = 0; f.outer <= f.count; f.outer = f.outer + 1) {
        f.car = *f.cursor;
        f.cursor = f.cursor + 1;
        FUN_004c9230(f.car, f.outer);
        *(unsigned short *)(&DAT_006b47fa + (unsigned int)f.car * 0x1b0) = (unsigned short)DAT_006adb1e;
        *(unsigned short *)(&DAT_006b488a + (unsigned int)f.car * 0x1b0) = (unsigned short)DAT_006adb1e;
        *(unsigned short *)(&DAT_006b491a + (unsigned int)f.car * 0x1b0) = (unsigned short)DAT_006adb1e;
        FUN_00430bb0(f.car, 0);
        FUN_00430bb0(f.car, 1);
        FUN_00430bb0(f.car, 2);
        for (f.selector = 0; f.selector < (int)(9 - (unsigned int)(unsigned char)(&DAT_0069f2a3)[(unsigned int)f.car * 0xe78]);
            f.selector = f.selector + 1) {
            f.random_row = rand() * 0x13 / 0x7fff;
            f.position = (int)FUN_004c9950(f.car, f.random_row);
            if (f.position < (int)((unsigned char)(&DAT_00715f80)[f.random_row] - 1)) {
                f.position = f.position + 1;
                *(&DAT_0069f16c + (unsigned int)f.car * 0xe78 + f.random_row * 0x10 + f.position) = (unsigned char)f.position;
            }
        }
        for (f.selector = 0; f.selector < 0x4e; f.selector = f.selector + 1) {
            if ((((&DAT_006adb21)[f.selector * 0xae] == f.car) &&
                ((unsigned char)(&DAT_006adb22)[f.selector * 0xae] < 2)) &&
                (0x27 < (unsigned char)(&DAT_006adb2a)[f.selector * 0xae])) {
                f.flags[f.car] = (((&DAT_006adb22)[f.selector * 0xae] + 1) + 0) | f.flags[f.car];
            }
        }
    }
    FUN_004c95b0();
    FUN_004c99d0();
    f.selector = FUN_004c3bb0(0xc);
    if ((&DAT_0069eb3b)[f.selector * 0xe78] == 0) {
        f.random_front = rand() * 0xd / 0x7fff;
        f.random_rear = rand() * 0x1c / 0x7fff;
        if (0 < ((int)(unsigned char)(&DAT_0069eb50)[f.random_front * 0xe78] + 1) * rand() / 0x7fff) {
            FUN_00464a80(f.random_front, f.selector, f.random_rear);
        }
    }
}
