// MATCH: exact
// Oracle function at virtual address 0x00410f70.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int credits_page;
extern int credits_pages;
extern char credits_page_lines[];
extern char credits_page_first[];
extern int panel_y;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_centred_text();
extern int show_panel();
extern int refresh_panel();
extern int capitalise_words();
extern int palette_is_black();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_credits_text(int flags)
{
    int local_1;
    int string_id_5;
    int y;
    int local_2;
    int the_text;

    string_id_5 = 0x1388;
    if ((flags & 4) != 0) {
    }
    else {
        show_panel(4);
    }
    string_id_5 += *(int *)(credits_page_first + credits_page * 4);
    y = panel_y + 0x28;
    y += (0xc - *(int *)(credits_page_lines + credits_page * 4)) / 2 << 4;
    local_1 = 0;
    for (; *(int *)(credits_page_lines + credits_page * 4) > local_1; local_1++, string_id_5++) {
        LoadStringA(app_instance, string_id_5, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        if (*(char *)(the_text) == 0x2a) {
            if (palette_is_black() != 0) {
                text_colour = 0x8e;
            }
            else {
                text_colour = 0x64;
            }
            the_text++;
        }
        else {
            text_colour = 0xdc;
        }
        capitalise_words(the_text);
        draw_centred_text(the_text, 0x140, y, 0);
        y += 0x10;
    }
    local_2 = credits_page;
    credits_page++;
    if (credits_pages < local_2) {
        credits_page = 0;
    }
    if ((flags & 4) != 0) {
    }
    else {
        refresh_panel();
    }
}
