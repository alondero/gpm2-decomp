// MATCH: exact
// Oracle function at virtual address 0x0041db30.

extern char DAT_0069d25e;
extern char DAT_006ac4fc;
extern char DAT_006ad16c;
extern char DAT_006b3d4c;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004253d0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0041db30(int param_1)
{
    struct {
        int loop;
        int value;
        int colourbase;
    } frame;

    for (frame.loop = 0; frame.loop < 5; frame.loop = frame.loop + 1) {
        switch ((int)(char)DAT_006e9328) {
        case 4:
            frame.value = (int)*(short *)(&DAT_006b3d4c + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
            break;
        case 5:
            frame.value = (int)*(short *)(&DAT_006ac4fc + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
            break;
        case 6:
            frame.value = (int)*(short *)(&DAT_006ad16c + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
            break;
        case 7:
            frame.value = (int)*(short *)(&DAT_0069d25e + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4e);
            break;
        }
        frame.colourbase = (4 - frame.loop) * 6;
        FUN_004253d0(0x82, frame.loop * 0x14 + 0x112, 0x2d, 0xd, frame.value, frame.colourbase + 3, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004037b0(frame.value, 0x96, frame.loop * 0x14 + 0x112, 0);
    }
    if ((param_1 & 2) != 0) {
        FUN_0044d670(0x82, 0x112, 0xaf, 0x188);
    }
}
