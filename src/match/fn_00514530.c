// MATCH: exact
// Oracle function at virtual address 0x00514530. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;

int FUN_00514530(int car)
{
    struct frame {
        int ii;
        int best;
        int score;
    } f;

    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        f.best = *(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x1e] - ((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x21];
    } else {
        f.best = *(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x1c];
    }
    for (f.ii = 0; f.ii < 4; f.ii++) {
        if (((unsigned char *)DAT_00638ba8)[f.ii + car * 0x606 + 0x5e] != 0xff) {
            f.score = ((unsigned char *)DAT_00638ba8)[f.ii + car * 0x606 + 0x5e] - ((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x21];
            if (f.best > (f.score + 0) && f.score > 0) {
                f.best = f.score;
            }
        }
    }
    f.best += 2;
    f.best = (*(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] < f.best ? *(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] : f.best) > 0 ? (*(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] < f.best ? *(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] : f.best) : 0;
    return f.best;
}
