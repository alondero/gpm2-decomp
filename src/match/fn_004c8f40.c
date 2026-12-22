// MATCH: exact
// Oracle function at virtual address 0x004c8f40.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61e;
extern char DAT_0069f61f;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb80;

void FUN_004c8f40(void)
{
    struct {
        unsigned int local_28;
        int unused_20;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        unsigned int local_8;
    } s;

    s.local_18 = -1;
    s.local_14 = -1;
    s.local_c = -1;
    for (s.local_28 = 0; (int)s.local_28 < 0x4e; s.local_28 = s.local_28 + 1) {
        if (((&DAT_006adb80)[s.local_28 * 0xae] == 0) && ((&DAT_006adb21)[s.local_28 * 0xae] != 14))
        {
            s.local_c = s.local_28;
        }
    }
    s.local_8 = 0xffffffff;
    if (s.local_c == -1) {
        for (s.local_28 = 0; (int)s.local_28 < 0xd; s.local_28 = s.local_28 + 1) {
            if ((*(short *)(&DAT_0069f3e2 + (DAT_006adb1e - 1) * 0x1c + s.local_28 * 0xe78) == 0) &&
                ((&DAT_0069eb3b)[s.local_28 * 0xe78] != 2)) {
                s.local_8 = s.local_28;
                break;
            }
        }
    }
    else {
        s.local_8 = (unsigned int)(unsigned char)(&DAT_006adb21)[s.local_c * 0xae];
    }
    if (s.local_8 == 0xffffffff) {
    }
    else {
        for (s.local_28 = 0; (int)s.local_28 < 0xd; s.local_28 = s.local_28 + 1) {
            for (s.local_10 = 0; s.local_10 < 3; s.local_10 = s.local_10 + 1) {
                if ((&DAT_0069f61e)[s.local_28 * 0xe78 + s.local_10] == 1) {
                    s.local_18 = s.local_28;
                    s.local_20 = s.local_10;
                }
                else if ((&DAT_0069f61e)[s.local_28 * 0xe78 + s.local_10] == 2) {
                    s.local_14 = s.local_28;
                    s.local_1c = s.local_10;
                }
            }
        }
        s.local_8 = (unsigned int)(unsigned char)(&DAT_006adb21)[s.local_c * 0xae];
        if (s.local_18 != -1) {
            (&DAT_0069f61e)[s.local_18 * 0xe78 + s.local_20] = (&DAT_0069f61e)[s.local_8 * 0xe78 + ((s.local_20 + 0) + 0)];
        }
        if (s.local_14 != -1) {
            (&DAT_0069f61e)[s.local_14 * 0xe78 + s.local_1c] = (&DAT_0069f61e)[s.local_8 * 0xe78 + ((s.local_1c + 0) + 0)];
        }
        (&DAT_0069f61e)[s.local_8 * 0xe78] = 1;
        (&DAT_0069f61f)[s.local_8 * 0xe78] = 2;
    }
}
