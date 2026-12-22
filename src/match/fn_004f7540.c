// MATCH: exact
// Oracle function at virtual address 0x004f7540.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int restore_area(int x, int y, int width, int height);
int draw_times_heading(void);
int draw_team_times(void);
int update_positions(void);
int draw_race_name_bar(void);

void draw_positions_window(void)
{
    int the_width;
    int text_3;
    int text_4;

    restore_area(0, 0, 0x13a, 0xe2);
    draw_race_name_bar();
    if (((session_type == 1) || (session_type == 3)) || (session_type == 4)) {
        LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
        text_3 = (int)&text_buffer;
        the_width = text_width(text_3, 10);
        text_colour = 10;
        LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        draw_text(text_4, 0x9d - the_width / 2, 0x5a, 10);
    }
    else {
        draw_times_heading();
        if ((&session_type)[0] == 2) {
            draw_team_times();
        }
        else {
            update_positions();
        }
    }
}
