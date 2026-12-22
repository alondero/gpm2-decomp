// MATCH: exact
// Oracle function at virtual address 0x004a51a0.

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645fe4;
extern unsigned char DAT_006514e0;
extern unsigned char DAT_006514e2;
extern unsigned char DAT_006514e4;
extern unsigned char DAT_006514e6;
extern unsigned char DAT_006514e8;
extern unsigned char DAT_006514ea;
extern unsigned char DAT_006514ec;
extern unsigned char DAT_0066e4e0;
int FUN_0041de80(unsigned int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

void FUN_004a51a0(void)
{
    struct {
        int row;
        int car;
    } f;

    for (f.row = 0; f.row < 0xd; f.row = f.row + 1) {
        *(short *)(&DAT_006514e0 + f.row * 0xe) = FUN_0041de80(f.row, 4) + 1;
        *(short *)(&DAT_006514e2 + f.row * 0xe) = FUN_0041de80(f.row, 5) + 1;
        *(short *)(&DAT_006514e4 + f.row * 0xe) = FUN_0041de80(f.row, 6) + 1;
        if (FUN_004417d0(f.row, 2) != 0) {
            *(unsigned short *)(&DAT_006514e6 + f.row * 0xe) = 3;
        }
        else {
            *(unsigned short *)(&DAT_006514e6 + f.row * 0xe) = 2;
        }
        *(unsigned short *)(&DAT_006514e8 + f.row * 0xe) = 3;
        *(unsigned short *)(&DAT_006514ea + f.row * 0xe) = 100;
        *(unsigned short *)(&DAT_006514ec + f.row * 0xe) = 4;
    }
    if (DAT_0057b2ee != 0) {
        DAT_00645fe4 = 0;
        for (f.car = 0; f.car < 0x27; f.car = f.car + 1) {
            *(short *)(f.car * 0x606 + 0x74 + DAT_00638ba8) =
                *(short *)(f.car * 0x606 + 0x74 + DAT_00638ba8) | 0x200;
        }
    }
    else {
        DAT_00645fe4 = 1;
    }
    for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
        (&DAT_0066e4e0)[f.row] = 0xff;
    }
}
