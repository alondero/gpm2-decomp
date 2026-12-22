// MATCH: exact
// Oracle function at virtual address 0x004a7350.

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515d6[];
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac4fe;
extern unsigned char DAT_006ac500;
extern unsigned char DAT_006ac502;
extern unsigned char DAT_006ac504;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad16e;
extern unsigned char DAT_006ad170;
extern unsigned char DAT_006ad172;
extern unsigned char DAT_006ad174;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d4e;
extern unsigned char DAT_006b3d50;
extern unsigned char DAT_006b3d52;
extern unsigned char DAT_006b3d54;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);

void FUN_004a7350(void)
{
    struct {
        int remaining;
        int current;
        int outer;
        int result;
        int values[6];
        int inner;
    } frame;

    frame.inner = 0;
    frame.outer = 0;
    frame.values[0] = 1;
    frame.values[1] = 0;
    frame.values[2] = 0;
    frame.values[3] = 0;
    frame.values[4] = 0;
    frame.values[5] = 0;
    for (; frame.outer < 3; frame.outer = frame.outer + 1) {
        switch (frame.outer) {
        case 0:
            frame.result = FUN_00441650(DAT_0069c994);
            frame.values[1] = (int)*(short *)(&DAT_006b3d54 + frame.result * 0x4c);
            frame.values[2] = (int)*(short *)(&DAT_006b3d52 + frame.result * 0x4c);
            frame.values[3] = (int)*(short *)(&DAT_006b3d50 + frame.result * 0x4c);
            frame.values[4] = (int)*(short *)(&DAT_006b3d4e + frame.result * 0x4c);
            frame.values[5] = (int)*(short *)(&DAT_006b3d4c + frame.result * 0x4c);
            break;
        case 1:
            frame.result = FUN_004416b0(DAT_0069c994);
            frame.values[1] = (int)*(short *)(&DAT_006ac504 + frame.result * 0x4c);
            frame.values[2] = (int)*(short *)(&DAT_006ac502 + frame.result * 0x4c);
            frame.values[3] = (int)*(short *)(&DAT_006ac500 + frame.result * 0x4c);
            frame.values[4] = (int)*(short *)(&DAT_006ac4fe + frame.result * 0x4c);
            frame.values[5] = (int)*(short *)(&DAT_006ac4fc + frame.result * 0x4c);
            break;
        case 2:
            frame.result = FUN_00441710(DAT_0069c994);
            frame.values[1] = (int)*(short *)(&DAT_006ad174 + frame.result * 0x4c);
            frame.values[2] = (int)*(short *)(&DAT_006ad172 + frame.result * 0x4c);
            frame.values[3] = (int)*(short *)(&DAT_006ad170 + frame.result * 0x4c);
            frame.values[4] = (int)*(short *)(&DAT_006ad16e + frame.result * 0x4c);
            frame.values[5] = (int)*(short *)(&DAT_006ad16c + frame.result * 0x4c);
            break;
        }
        frame.remaining = (int)*(short *)(&DAT_006515b0 + DAT_0069c994 * 0x62 + frame.outer * 2);
        for (frame.inner = 0; frame.inner < 6; frame.inner = frame.inner + 1) {
            frame.current = frame.values[frame.inner];
            if (frame.current > frame.remaining) {
                frame.current = frame.remaining;
            }
            frame.remaining = frame.remaining - -(-frame.current);
            *(short *)(DAT_006515d6 + (DAT_0069c994 * 0x62 + sizeof(char) - 1) + (frame.inner * 2 + sizeof(char) - 1) + frame.outer * 0xc) = (short)frame.current;
        }
    }
}
