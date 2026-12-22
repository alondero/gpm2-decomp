// MATCH: exact
// Oracle function at virtual address 0x0041dcd0.

extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00403830();
unsigned int FUN_0041ddc0(unsigned int param_1, int param_2);
int FUN_0041de80(unsigned int param_1, int param_2);
int FUN_0041e0c0(unsigned int param_1, int param_2);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_0041dcd0(unsigned char param_1)
{
    struct {
        int first;
        int width;
        unsigned int text;
    } f;

    f.first = FUN_0041ddc0((int)DAT_006e9328, DAT_006e8b04);
    f.width = 0xf4;
    FUN_0049d850(0x6e, 0xe9, 0x19, 0x11);
    FUN_0049d850(f.width, 0xe9, 0x13a - f.width, 0x11);
    DAT_006dd4f8 = 0xb;
    f.text = FUN_0041de80((int)DAT_006dc7e0, (int)DAT_006e9328);
    FUN_004037b0(f.text, 0x6e, 0xec, 0);
    FUN_00403830(f.first + FUN_0041e0c0((int)DAT_006dc7e0, (int)DAT_006e9328), f.width, 0xec, 0);
    if ((param_1 & 2) == 2) {
        FUN_0044d670(0x6e, 0xef, 0x126, 0xfa);
    }
}
