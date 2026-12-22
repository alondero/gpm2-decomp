// MATCH: exact
// Oracle function at virtual address 0x004159b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_2;
extern unsigned char DAT_006b7588;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int panel_control_count;
int draw_panel_text();
unsigned char * driver_name(int driver);
int find_driver(unsigned int team, unsigned int seat);
int frame_controls(int first, int last, unsigned int flags);

void draw_driver_new_role_panel(void)
{
    struct {
        int text;
        int text_2;
        int loop;
        int x;
        int result;
    } f;

    f.loop = 0;
    f.x = 0x6e;
    frame_controls(1, panel_control_count - 1, 1);
    for (; f.loop < 3; f.loop = f.loop + 1) {
        if (DAT_006b7588 == f.loop) {
            text_colour = -0x24;
        }
        else {
            text_colour = 11;
        }
        f.result = find_driver((int)player_team, f.loop) - 1;
        if (0 <= f.result) {
            draw_panel_text(driver_name(f.result), f.x, f.loop * 0x14 + 0x28, 0, (int)text_colour);
            LoadStringA(app_instance, f.loop + 0x134, &text_buffer, 0xff);
            f.text_2 = (int)&text_buffer;
            draw_panel_text(f.text_2, 0x14, f.loop * 0x14 + 0x28, 0, (int)text_colour);
        }
    }
    LoadStringA(app_instance, 0x1fdb, &text_buffer, 0xff);
    f.text = (int)&text_buffer;
    draw_panel_text(f.text, 0x14, 0x6e, 0, 0xdc);
    draw_panel_text(driver_name(find_driver((int)player_team, page_choice_2) - 1), 0x14, 0x7e, 0, 100);
}
