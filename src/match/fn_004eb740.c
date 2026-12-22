// MATCH: exact
// Oracle function at virtual address 0x004eb740.

extern unsigned char DAT_005b0ae0;
extern unsigned int DAT_005b0b04;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b3940;
extern unsigned int DAT_006f7344;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004eb740(void)
{
    struct frame {
        unsigned char *row;
        int ypos;
        int xpos;
        int counter;
        int scroll;
    } f;

    f.scroll = DAT_005b0b04;
    f.counter = 0;
    f.ypos = 0x32;
    for (; f.counter < 10; f.counter = f.counter + 1) {
        if (f.scroll < 0x32) {
            f.xpos = 0x32;
        }
        else {
            f.xpos = f.scroll;
        }
        if ((0x32 < f.xpos) && (f.xpos < 0x1fe)) {
            FUN_0049d850(f.xpos, f.ypos, 0x27e - f.xpos, 0x1e);
            FUN_004091c0(f.counter, f.xpos, f.ypos, 0x80, 0x1e, DAT_006f7344);
            if (f.xpos + 0x82 < 0x1fe) {
                if (0 <= (int)((unsigned int)DAT_005b0ae0 + f.counter)) {
                    f.row = &DAT_006b1620 + ((unsigned int)DAT_005b0ae0 + f.counter) * 0x15;
                }
                else {
                    f.row = &DAT_006b3940 + (-(int)((unsigned int)DAT_005b0ae0 + f.counter) - 1) * 0x14;
                }
                FUN_0040d810(f.row, f.xpos + 0x82, f.ypos, 10, 0x1fe, 0);
            }
        }
        f.scroll = f.scroll + 0x32;
        f.ypos = f.ypos + 0x23;
    }
    DAT_005b0b04 = DAT_005b0b04 - 10;
    FUN_0044d6a0(0x32, 0x32, 0x1d6, 400);
}
