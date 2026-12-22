// MATCH: exact
// Oracle function at virtual address 0x004810e0.

extern int restart_sound;
extern unsigned char DAT_00718784;
extern int play_music();
extern int window_is_open();

void play_race_tune(void)
{
    restart_sound = 1;
    if (window_is_open(1) == 0) {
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
