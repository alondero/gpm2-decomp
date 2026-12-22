// MATCH: exact
// Oracle function at virtual address 0x004297a0.

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006b7424;
extern unsigned int DAT_006b7568;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int atoi();
int atol();
int memcpy();

void FUN_004297a0(void)
{
    struct {
        char packet[2];
        char copy[54];
        int first;
        char *record;
        int second;
    } frame;

    frame.first = (unsigned int)(unsigned char)(&DAT_006adb21)[DAT_006b7568 * 0xae];
    frame.second = (unsigned int)(unsigned char)(&DAT_006adb22)[DAT_006b7568 * 0xae];
    frame.record = &DAT_0069eb30 + frame.first * 0xe78 + (frame.second + 4) * 0x34 + 0x3b4;
    frame.record[0x30] = 1;
    *frame.record = DAT_006b7424;
    frame.record[6] = (char)atoi(&DAT_00690a10 + 100);
    *(long *)(frame.record + 2) = atol(&DAT_00690a10 + 0x32);
    *(long *)(frame.record + 8) = atol(&DAT_00690a10 + 0x96);
    *(long *)(frame.record + 0xc) = atol(&DAT_00690a10 + 200);
    *(unsigned short *)(frame.record + 0x32) = (unsigned short)(unsigned char)(&DAT_006adb29)[DAT_006b7568 * 0xae];
    if (DAT_0057b2ee != 0) {
        memcpy(frame.copy, frame.record, 0x34);
        frame.packet[0] = (char)frame.first;
        frame.packet[1] = (char)(frame.second + 4);
        FUN_00506c40(0x4a, 0, 0xfe, 0, frame.packet, 0x36);
    }
}
