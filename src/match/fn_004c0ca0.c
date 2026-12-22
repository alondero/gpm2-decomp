// MATCH: exact
// Oracle function at virtual address 0x004c0ca0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

void FUN_004c0ca0(void)
{
    struct {
        int loop;
        int first;
        int second;
    } frame;

    for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
        if ((&DAT_0069eb3b)[frame.loop * 0xe78] == 0) {
            frame.first = FUN_004417d0(frame.loop, 2) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 1) - 1;
                if ((0 <= frame.second) &&
                    (*(unsigned int *)(&DAT_006adb24 + frame.second * 0xae) < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    (&DAT_006adb22)[frame.second * 0xae] = 2;
                    (&DAT_006adb22)[frame.first * 0xae] = 1;
                }
            }
            frame.first = FUN_004417d0(frame.loop, 1) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 0) - 1;
                if ((0 <= frame.second) &&
                    (*(unsigned int *)(&DAT_006adb24 + frame.second * 0xae) < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    (&DAT_006adb22)[frame.second * 0xae] = 1;
                    (&DAT_006adb22)[frame.first * 0xae] = 0;
                }
            }
            frame.first = FUN_004417d0(frame.loop, 2) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 1) - 1;
                if ((0 <= frame.second) &&
                    (*(unsigned int *)(&DAT_006adb24 + frame.second * 0xae) < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    (&DAT_006adb22)[frame.second * 0xae] = 2;
                    (&DAT_006adb22)[frame.first * 0xae] = 1;
                }
            }
        }
    }
    for (frame.second = 0; frame.second < 0x4e; frame.second = frame.second + 1) {
        if ((((0x30 < (unsigned char)(&DAT_006adb28)[frame.second * 0xae]) ||
            ((unsigned char)(&DAT_006adb28)[frame.second * 0xae] < 0)) ||
            (0x30 < (unsigned char)(&DAT_006adb29)[frame.second * 0xae])) ||
            ((unsigned char)(&DAT_006adb29)[frame.second * 0xae] < 0)) {
            (&DAT_006adb29)[frame.second * 0xae] = 0x30;
            (&DAT_006adb28)[frame.second * 0xae] = (&DAT_006adb29)[frame.second * 0xae];
        }
    }
}
