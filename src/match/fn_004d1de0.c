// MATCH: exact
// Oracle function at virtual address 0x004d1de0.

extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb66;
extern unsigned char DAT_0069eb68;
extern unsigned char DAT_0069eb6a;
extern unsigned char DAT_0069eb6c;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006adb1e;
extern char DAT_006b47fa[];
extern unsigned char DAT_006b4808[];
extern short DAT_00716120;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_004d1de0(unsigned int param_1, int param_2)
{
    struct {
        int loop[1];
        unsigned int packet[21];
        unsigned int *out;
    } frame;

    frame.out = frame.packet;
    *frame.out = param_2;
    frame.out = frame.out + 1;
    *frame.out = (int)DAT_00716120;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)DAT_006adb1e;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)(unsigned char)(&DAT_0069eb35)[param_2 * 0xe78];
    frame.out = frame.out + 1;
    *frame.out = *(unsigned int *)(&DAT_0069f4ec + param_2 * 0xe78);
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)(unsigned char)(&DAT_0069eb6c)[param_2 * 0xe78];
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)*(unsigned short *)(&DAT_0069eb6a + param_2 * 0xe78);
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)*(unsigned short *)(&DAT_0069eb68 + param_2 * 0xe78);
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)*(unsigned short *)(&DAT_0069eb66 + param_2 * 0xe78);
    frame.out = frame.out + 1;
    for (frame.loop[0] = 0; frame.loop[0] < 3; frame.loop[0] = frame.loop[0] + 1) {
        *frame.out = (unsigned int)(unsigned char)((unsigned char (*)[0x90])(DAT_006b4808 + param_2 * 0x1b0))[frame.loop[0]][0];
        frame.out = frame.out + 1;
        *frame.out = (int)*(short *)&((unsigned char (*)[0x90])(DAT_006b47fa + param_2 * 0x1b0))[frame.loop[0]][0];
        frame.out = frame.out + 1;
    }
    FUN_00506c40(0x56, 0, param_1, 0, frame.packet, 0x54);
}
