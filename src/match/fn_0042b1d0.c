// MATCH: exact
// Oracle function at virtual address 0x0042b1d0.

extern unsigned char DAT_006adb29;
unsigned char * FUN_0042aef0(int param_1, int param_2);
unsigned int FUN_0042b140(unsigned int param_1, unsigned int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_0042b1d0(unsigned int param_1, unsigned int param_2)
{
    struct {
        unsigned char *rec;
        int result;
        int index;
    } frame;

    frame.index = FUN_004417d0(param_1, param_2) - 1;
    if ((frame.index >= 0) && (FUN_0042b140(param_1, param_2) != 0)) {
        frame.rec = FUN_0042aef0(param_1, param_2);
        frame.result = (int)(unsigned char)(&DAT_006adb29)[frame.index * 0xae] <= (int)*(short *)(frame.rec + 0x32)
            ? (int)*(short *)(frame.rec + 0x32) : (int)(unsigned char)(&DAT_006adb29)[frame.index * 0xae];
        return frame.result;
    }
    else {
        return 0;
    }
}
