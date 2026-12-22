// MATCH: exact
// Oracle function at virtual address 0x0047a9f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char text_buffer;
extern short player_team;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int FUN_0047aad0(void);
int FUN_0047b000(void);
int FUN_0047df70(int team);
int FUN_0047e000(int team);

void FUN_0047a9f0(void)
{
    struct {
        char *second;
        char *first;
    } s;

    LoadStringA(app_instance, 0x1892, &text_buffer, 0xff);
    s.first = &text_buffer;
    open_panel(s.first, 0x1c4, 0x13a, 0, FUN_0047aad0, FUN_0047b000);
    add_panel_buttons(1);
    if ((FUN_0047df70((int)player_team) != 0) || (FUN_0047e000((int)player_team) != 0)) {
        LoadStringA(app_instance, 0x1893, &text_buffer, 0xff);
        s.second = &text_buffer;
        add_panel_control(0, s.second, 0, 0, 2, 0x67, 1, 0, 0x5000);
    }
    show_panel(0);
}
