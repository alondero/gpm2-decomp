// MATCH: exact
// Oracle function at virtual address 0x004433b0.

extern int panel_y;
extern int panel_x;
extern char ui_mode;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int fill_area(int x, int y, int width, int height, int colour);
int restore_area(int x, int y, int width, int height);

void redraw_text(unsigned int text, int x, int y, int width, unsigned int font)
{
    struct {
        int height;
        int result;
    } s;

    s.result = text_width(text, font);
    s.height = 0x10;
    if (ui_mode == '\n') {
        x = x + panel_x;
        y = y + panel_y;
        fill_area(x, y, width, s.height, 0xe);
    }
    else {
        restore_area(x, y, width, s.height);
    }
    width = width < s.result ? s.result : width;
    draw_text(text, x, y, font);
    goto end;
end:
    ;
}
