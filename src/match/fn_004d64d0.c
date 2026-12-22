// MATCH: exact
// Oracle function at virtual address 0x004d64d0.

extern unsigned int network_player;
extern unsigned int DAT_005c9490;
extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
extern unsigned char DAT_00719a20;
extern char *saved_screen;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_004d6b20(int param_1);

void FUN_004d64d0(int param_1, int param_2)
{
    struct {
        int tile;
        int picture;
    } f;

    f.picture = param_1;
    f.tile = (unsigned char)((char *)saved_screen)[*(int *)(&DAT_005c94a4 + param_1 * 0xc) * 0x280 + *(int *)(&DAT_005c94a0 + param_1 * 0xc)];
    if (((param_2 & 2) == 0) && (param_1 == DAT_005c9490)) {
        f.picture = 4;
    }
    if ((FUN_004d6b20(param_1) == 5) && (((&network_player)[0]) != param_1)) {
    }
    else {
        draw_picture(f.picture, *(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10, &DAT_00719a20);
    }
    if ((param_2 & 1) != 0) {
        show_area(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    }
}
