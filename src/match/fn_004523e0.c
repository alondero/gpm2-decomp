// MATCH: exact
// Oracle function at virtual address 0x004523e0.

extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_0069df04;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb39;
extern unsigned char DAT_0069eb3a;
extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069f2a2;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006adb89;
int FUN_0042ae40(int param_1, int param_2);
unsigned int FUN_0042ae80(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00452350(unsigned int param_1);

unsigned int FUN_004523e0(int param_1, unsigned int param_2)
{
    struct {
        int flag;
        int category;
        int loop;
        int temp;
    } frame;

    frame.category = FUN_00452350(param_2);
    if (frame.category > 4) {
        return 1;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (4 < (unsigned char)(&DAT_0069f2a8)[param_1 * 0xe78])) {
        return 2;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (*(int *)(&DAT_0069def6 + param_2 * 0x20) == 0) &&
        ((unsigned char)(&DAT_0069f2a8)[param_1 * 0xe78] < 8)) {
        frame.flag = 0;
        if ((int)(unsigned char)(&DAT_0069eb58)[param_1 * 0xe78] ==
            *(short *)(&DAT_0069defe + param_2 * 0x20)) {
            frame.flag = 1;
        }
        else {
            for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
                frame.temp = FUN_004417d0(param_1, frame.loop) - 1;
                if ((frame.temp >= 0) &&
                    ((int)(unsigned char)(&DAT_006adb89)[frame.temp * 0xae] ==
                    *(short *)(&DAT_0069defe + param_2 * 0x20))) {
                    frame.flag = 1;
                }
                if (FUN_0042ae40(param_1, frame.loop) != 0) {
                    frame.temp = FUN_0042ae80(param_1, frame.loop);
                    if ((int)(unsigned char)(&DAT_006adb89)[frame.temp * 0xae] ==
                        *(short *)(&DAT_0069defe + param_2 * 0x20)) {
                        frame.flag = 1;
                    }
                }
            }
        }
        if (frame.flag == 0) {
            return 3;
        }
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (3 < (unsigned char)(&DAT_0069eb37)[param_1 * 0xe78]) &&
        ((unsigned char)(&DAT_0069eb37)[param_1 * 0xe78] != 0xff)) {
        return 4;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1) &&
        (*(int *)(&DAT_0069def6 + param_2 * 0x20) == 0)) {
        if (((int)(unsigned char)(&DAT_0069eb58)[param_1 * 0xe78] == *(short *)(&DAT_0069defe + param_2 * 0x20)) ||
            ((int)(unsigned char)(&DAT_006adb89)[(FUN_004417d0(param_1, 0) - 1) * 0xae] == *(short *)(&DAT_0069defe + param_2 * 0x20)) ||
            ((int)(unsigned char)(&DAT_006adb89)[(FUN_004417d0(param_1, 1) - 1) * 0xae] == *(short *)(&DAT_0069defe + param_2 * 0x20))) {
            goto postguard;
        }
        if (FUN_004417d0(param_1, 2) != 0) {
            if ((int)(unsigned char)(&DAT_006adb89)[(FUN_004417d0(param_1, 2) - 1) * 0xae] == (int)(unsigned char)(&DAT_0069eb58)[param_1 * 0xe78]) {
                goto postguard;
            }
        }
        return 5;
    }
postguard:;
    if ((frame.category >= 2) &&
        (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1)) {
        return 6;
    }
    if (((unsigned char)(&DAT_0069eb35)[param_1 * 0xe78] != param_2) &&
        (frame.category >= 1) &&
        (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 0)) {
        return 7;
    }
    if ((unsigned int)(*(int *)(&DAT_0069def6 + param_2 * 0x20) * 3) >=
        *(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78)) {
        return 8;
    }
    if ((unsigned char)(&DAT_0069eb35)[param_1 * 0xe78] != param_2) {
        if ((unsigned char)(&DAT_0069eb39)[param_1 * 0xe78] == param_2) {
            return 9;
        }
        if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
            ((unsigned char)(&DAT_0069eb3a)[param_1 * 0xe78] == param_2)) {
            return 10;
        }
    }
    if (3 < (unsigned char)(&DAT_0069f2a2)[param_1 * 0xe78]) {
        return 0xb;
    }
    if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) {
        return -1;
    }
    if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1) {
        return -2;
    }
    else {
        return -3;
    }
}
