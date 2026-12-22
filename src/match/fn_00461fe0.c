// MATCH: exact
// Oracle function at virtual address 0x00461fe0.

extern unsigned char DAT_0069ebcc;
extern int DAT_0069c994;

int FUN_00461fe0(int param_1)
{
    struct {
        int loop;
        int score;
        int dead;
    } frame;

    frame.loop = 0;
    frame.dead = DAT_0069c994;
    frame.score = 100;
    for (; frame.loop < 0x13; frame.loop = frame.loop + 1) {
        frame.score -= (unsigned char)(&DAT_0069ebcc)[param_1 * 0xe78 + frame.loop];
    }
    return frame.score;
}
