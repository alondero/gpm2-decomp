// MATCH: exact
// Oracle function at virtual address 0x004810e0.

extern int DAT_0061b258;
extern unsigned char DAT_00718784;
extern int play_music();
extern int FUN_004f5890();

void FUN_004810e0(void)
{
    DAT_0061b258 = 1;
    if (FUN_004f5890(1) == 0) {
        switch (DAT_00718784) {
        case 0:
            play_music(0x27, 0);
            break;
        case 1:
            play_music(0x28, 0);
            break;
        case 2:
            play_music(0x29, 0);
            break;
        default:
            play_music(0x2a, 0);
            break;
        }
    }
    else {
        switch (DAT_00718784) {
        case 0:
            play_music(0x2b, 0);
            break;
        case 1:
            play_music(0x2c, 0);
            break;
        case 2:
            play_music(0x2d, 0);
            break;
        default:
            play_music(0x2e, 0);
            break;
        }
    }
    DAT_00718784++;
    if (DAT_00718784 >= 4) {
        DAT_00718784 = 0;
    }
}
