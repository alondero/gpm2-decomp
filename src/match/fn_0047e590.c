// MATCH: exact
// Oracle function at virtual address 0x0047e590.

extern char DAT_0069eccc;
extern char DAT_0069f2a4;
extern char DAT_006b2e40;
extern char DAT_006b2e42;
extern char DAT_006b2e46;
extern char DAT_00717ec8;
extern char DAT_007180f0;

unsigned int FUN_0047e590(int param_1, int param_2, int param_3)
{
    struct {
        unsigned int value;
        int zero;
        int weights[5];
        int dead;
        unsigned int percent;
    } frame;

    frame.weights[0] = 0x2d;
    frame.weights[1] = 0x19;
    frame.weights[2] = 0xf;
    frame.weights[3] = 10;
    frame.weights[4] = 5;
    frame.zero = 0;
    frame.dead = 0;
    frame.value = (unsigned int)(frame.weights[*(int *)(&DAT_007180f0 + param_3 * 4)] *
        *(int *)(&DAT_006b2e46 + param_2 * 0x1a)) / 100;
    if (*(unsigned int *)(&DAT_006b2e42 + param_2 * 0x1a) < frame.value) {
        frame.value = 0;
    }
    if (*(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + param_2 * 0x1a) * 4) == 0) {
        frame.percent = 100;
    }
    else {
        frame.percent = ((unsigned int)*(unsigned short *)(&DAT_0069eccc + param_2 * 2 + param_1 * 0xe78) * 100) /
            *(unsigned int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + param_2 * 0x1a) * 4);
        frame.percent = frame.percent < 100 ? frame.percent : 100;
    }
    if (((unsigned char)(&DAT_0069f2a4)[frame.zero * 0xe78] == '') && (frame.percent < 10)) {
        frame.percent = 10;
    }
    frame.value = (frame.value + 0) * frame.percent;
    frame.value = frame.value / 100;
    frame.value = frame.value + (param_2 / 10) * 1000;
    frame.value = frame.value / 1000;
    frame.value = frame.value * 1000;
    frame.value = *(unsigned int *)(&DAT_006b2e42 + param_2 * 0x1a) < frame.value ?
        *(unsigned int *)(&DAT_006b2e42 + param_2 * 0x1a) : frame.value;
    return frame.value;
}
