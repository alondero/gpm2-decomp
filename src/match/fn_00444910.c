// MATCH: exact
// Oracle function at virtual address 0x00444910.

extern unsigned char DAT_0069eb3b;
int FUN_004449a0(int param_1);
int FUN_005032e0(unsigned int param_1, unsigned int param_2);

void FUN_00444910(void)
{
    struct {
        int loop;
        int count;
    } frame;

    frame.count = 0;
    for (frame.loop = 0; frame.loop < 0xd; frame.loop++) {
        if ((&DAT_0069eb3b)[frame.loop * 0xe78] != '') {
            frame.count = FUN_004449a0(frame.loop);
            if (frame.count == 0) {
                return;
            }
            FUN_005032e0(frame.loop, frame.count);
            frame.count++;
        }
    }
}
