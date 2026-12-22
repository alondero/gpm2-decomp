// MATCH: exact
// Oracle function at virtual address 0x00475ec0.

extern char DAT_0069eea0;
extern short player_team;
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void FUN_00475ec0(int param_1, int role, int param_3)
{
    unsigned int y;
    int x;
    x = 0x82;

    y = role * 0x14 + 0x82;
    restore_area(x, y, 100, 0x10);
    restore_area(x + 0xa0, y, 0x28, 0x10);
    draw_bar(x, y, 100, 0x10,
        (int)*(short *)(&DAT_0069eea0 + (player_team * 0xe78 + param_1 * 2) + role * 0x18),
        100, 0);
    if ((param_3 & 2) != 0) {
        refresh_area(x, y, x + 0xc8, y + 0x10);
    }
}
