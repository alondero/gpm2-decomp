// MATCH: exact
// Oracle function at virtual address 0x0043bff0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern char title_buffer;
extern int app_instance;
extern short game_difficulty;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_team_selection_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);
int sprintf();

void draw_team_selection_panel(void)
{
    int title;
    int format_2;
    int h;
    char text [300];

    h = 0;
    draw_panel_title(0);
    frame_controls(2, 0xe, 1);
    LoadStringA((&app_instance)[0], (int)game_difficulty + 0x1cbb, &title_buffer, 0xff);
    title = (int)&title_buffer;
    LoadStringA(app_instance, 0x1ac6, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(text, format_2, title);
    draw_panel_text(text, 0x14, 0x10e, 0, 0xdc);
    for (; h < 0xd; h = h + 1) {
        draw_team_selection_row(h, 0);
    }
}
