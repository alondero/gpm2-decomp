// MATCH: exact
// Oracle function at virtual address 0x004b3bb0.

extern unsigned int DAT_005caf60;
extern unsigned int DAT_0061b258;
extern short DAT_0069eb24;
extern char s_play_main_tune_music_007194a8[];
int FUN_004b3530(int param_1);
int FUN_004b81e0(void);
int rand();

void FUN_004b3bb0(void)
{
    DAT_0061b258 = (unsigned int)((rand() * 0x14) / 0x7fff == 0);
    switch(DAT_0069eb24 & 7) {
    case 0:
        if (DAT_005caf60 != 9) {
            FUN_004b3530(9, 0);
        }
        break;
    case 1:
        if (DAT_005caf60 != 0xc) {
            FUN_004b3530(0xc, 0);
        }
        break;
    case 2:
        if (DAT_005caf60 != 0xd) {
            FUN_004b3530(0xd, 0);
        }
        break;
    case 3:
        if (DAT_005caf60 != 0x10) {
            FUN_004b3530(0x10, 0);
        }
        break;
    case 4:
        if (DAT_005caf60 != 0xb) {
            FUN_004b3530(0xb, 0);
        }
        break;
    case 5:
        if (DAT_005caf60 != 10) {
            FUN_004b3530(10, 0);
        }
        break;
    case 6:
        if (DAT_005caf60 != 0xf) {
            FUN_004b3530(0xf, 0);
        }
        break;
    default:
        if (DAT_005caf60 != 0xe) {
            FUN_004b3530(0xe, 0);
        }
        break;
    }
    FUN_004b81e0(s_play_main_tune_music_007194a8);
}
