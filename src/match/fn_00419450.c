// MATCH: exact
// Oracle function at virtual address 0x00419450.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f339;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006adb7f;
extern unsigned char DAT_006adb8b;
int FUN_00427580(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int memcpy();
int rand();

void FUN_00419450(unsigned char param_1, int param_2, unsigned char param_3)
{
    struct {
        int temp0;
        int temp1;
        int loop;
        int target;
        int bestindex;
        int value;
    } frame;

    frame.loop = 0;
    do {
        frame.target = (rand() * 0x1e) / 0x7fff + 0x1e;
    } while ((unsigned char)(&DAT_006adb21)[frame.target * 0xae] <= 0xd);
    if (0x4e <= param_2) {
    high_scan_loop:
        param_2 = param_2 - 1;
        if (param_2 >= 0) {
            if ((unsigned char)(&DAT_006adb21)[param_2 * 0xae] != 0xe) goto high_scan_loop;
        }
    high_scan_done:
        ;
    }
    else {
        if ((unsigned char)(&DAT_006adb21)[param_2 * 0xae] == 0xe) goto low_done;
    low_candidate:
        if (param_2 != 0x4e) {
            frame.value = 0x7fff;
            for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
                if (((unsigned char)(&DAT_0069eb3b)[frame.loop * 0xe78] == 0) &&
                    (*(unsigned short *)(&DAT_006adb5a + (FUN_004417d0(frame.loop, 0) - 1) * 0xae) <
                    (unsigned short)frame.value)) {
                    frame.value = *(unsigned short *)(&DAT_006adb5a + (FUN_004417d0(frame.loop, 0) - 1) * 0xae);
                    frame.bestindex = frame.loop;
                }
            }
            frame.temp1 = FUN_004417d0(frame.bestindex, 1);
            (&DAT_006adb22)[(frame.temp1 - 1) * 0xae] = 2;
            frame.temp0 = FUN_004417d0(frame.bestindex, 0);
            (&DAT_006adb22)[(frame.temp0 - 1) * 0xae] = 1;
            frame.value = FUN_004417d0(frame.bestindex, 2) - 1;
            if (0 <= frame.value) {
                memcpy(&DAT_006adb20 + frame.value * 0xae, &DAT_006adb20 + param_2 * 0xae, 0xae);
                (&DAT_006adb21)[frame.value * 0xae] = (unsigned char)frame.bestindex;
                (&DAT_006adb22)[frame.value * 0xae] = 0;
            }
        }
    low_done:
        ;
    }
    FUN_00427580(frame.target + 0x1e, param_2);
    if ((&DAT_006adb21)[param_2 * 0xae] != 14) {
        (&DAT_006adb21)[param_2 * 0xae] = param_1;
        (&DAT_006adb22)[param_2 * 0xae] = param_3;
    }
    (&DAT_006adb8b)[param_2 * 0xae] = 0;
    (&DAT_006adb7f)[param_2 * 0xae] = 0xff;
    (&DAT_0069f339)[(unsigned int)(unsigned char)(&DAT_006adb21)[param_2 * 0xae] * 0xe78 + param_2] = 0;
}
