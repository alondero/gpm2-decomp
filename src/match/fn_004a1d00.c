// MATCH: exact
// Oracle function at virtual address 0x004a1d00.

extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
int FUN_004a1f20(int param_1, int param_2);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_004a1d00(void)
{
    struct {
        int original;
        int first;
        int second;
        int next;
        int third;
        int current;
    } frame;

    frame.next = (int)DAT_0067db2c;
    frame.current = (int)DAT_00645d00;
    frame.original = (int)DAT_00645d00;
    DAT_00645d00 = -1;
    frame.next = frame.next + 1;
    if (frame.next == 3) {
        frame.next = 0;
    }
    else if ((frame.next == 2) && ((DAT_0066e508 & 8) == 0)) {
        frame.first = FUN_004a1f20(2, (int)DAT_00638cf0);
        frame.second = FUN_004a1f20(0, (int)DAT_00638cf0);
        frame.third = FUN_004a1f20(1, (int)DAT_00638cf0);
        if ((int)(&DAT_00645d00)[0] != frame.second) {
            if (((int)DAT_00645d00 != frame.third) &&
                (((*(unsigned char *)(frame.second * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
                (*(unsigned char *)(frame.third * 0x606 + 0x514 + DAT_00638ba8) < 8)) ||
                (8 <= *(unsigned char *)(frame.first * 0x606 + 0x514 + DAT_00638ba8)))) {
                frame.next = 0;
            }
        }
    network_candidate_done:
        ;
    }
    frame.next = FUN_0050bbd0((int)DAT_00638cf0, frame.next);
    frame.current = FUN_004a1f20(frame.next, (int)DAT_00638cf0);
    if (frame.current == -1) {
        DAT_00645d00 = (short)frame.original;
    }
    else {
        DAT_00645d00 = (short)frame.current;
        DAT_0067db2c = (short)frame.next;
    }
}
