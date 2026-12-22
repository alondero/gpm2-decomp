// MATCH: exact
// Oracle function at virtual address 0x00526b70.

extern int DAT_00638ba8;
extern char DAT_00645fe6;
extern short DAT_00646048;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern int DAT_006be744;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
extern char DAT_0071c4f0;
int FUN_00406de0();
unsigned char * FUN_004087b0(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00526b70(int param_1, int param_2)
{
    struct {
        int columnbase;
        int carid;
        int shade;
        int y;
        char text[8];
        int x;
    } frame;

    frame.carid = (int)*(short *)(&DAT_00645fe6 + param_1 * 2);
    if (param_1 >= 0xd) {
        frame.x = 0xf0;
    }
    else {
        frame.x = 0x23;
    }
    if (param_1 >= 0xd) {
        frame.columnbase = (param_1 - 0xd) * 0x10;
    }
    else {
        frame.columnbase = param_1 << 4;
    }
    frame.y = frame.columnbase + 0x24;
    sprintf(frame.text, &DAT_0071c4f0, FUN_00527180(frame.carid));
    if (DAT_00646048 == param_1) {
        DAT_006dd4f8 = 'd';
        frame.shade = (int)(char)DAT_006dd4f8;
    }
    else {
        DAT_006dd4f8 = 11;
        frame.shade = 0xdc;
    }
    FUN_00406de0(frame.text, frame.x, frame.y, 0, DAT_006dd4f8);
    FUN_00406de0(FUN_004087b0((int)*(short *)(frame.carid * 0x606 + 0x22 + DAT_00638ba8)),
        frame.x + 0x19, frame.y, 0, frame.shade);
    FUN_00406de0(&DAT_0069e0f0 +
        (unsigned int)(unsigned char)(&DAT_0069eb30)[*(short *)(frame.carid * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
        * 0x14, frame.x + 0x8c, frame.y, 0, (int)DAT_006dd4f8);
    if (param_2 != 0) {
        FUN_0044d6a0(frame.x + DAT_006e8eec, (DAT_006be744 + sizeof(char) - 1) + frame.y, 200, 0x10);
    }
}
