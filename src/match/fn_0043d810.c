// MATCH: exact
// Oracle function at virtual address 0x0043d810.

#include "control.h"
#include "team.h"

extern int panel_x;
extern int page_choice_1;
extern int panel_y;
extern int DAT_00697430;
extern int app_instance;
extern char text_buffer[];
extern int panel_flags;
extern int panel_control_count;
void load_backdrop(char *, int);
void open_panel(int, int, int, int, int, int);
void draw_team_logo_panel(void);
void team_logo_panel_action(void);
void add_customise_buttons(int);
void add_panel_area(int, int, int, int, int);
void show_panel(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_team_logo_panel(void)
{
    struct frame {
        int string;
        int x;
        int y;
    } f;

    f.x = panel_x + 0x19;
    f.y = panel_y + 0x37;
    load_backdrop("custom.pcx", 0x14);
    DAT_00697430 = teams[page_choice_1].logo;
    LoadStringA(app_instance, 0x118a, text_buffer, 0xff);
    f.string = (int)text_buffer;
    open_panel(f.string, 0x160, 0x140, 8, (int)draw_team_logo_panel, (int)team_logo_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags |= 0x20;
    add_customise_buttons(2);
    f.x = panel_x + 0x19;
    f.y = panel_y + 0x37;

    add_panel_area(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    add_panel_area(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    add_panel_area(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    add_panel_area(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    add_panel_area(1, f.x, f.y + 0x98, f.x + 0x130, f.y + 0xbe);

    add_panel_area(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    panel_controls[panel_control_count - 1].key = 0x4025;
    add_panel_area(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    panel_controls[panel_control_count - 1].key = 0x4027;
    add_panel_area(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    panel_controls[panel_control_count - 1].key = 0x4026;
    add_panel_area(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    panel_controls[panel_control_count - 1].key = 0x4028;
    show_panel(0);
}
