// MATCH: exact
// Oracle function at virtual address 0x004eeec0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_005b022c;
extern char DAT_005b0230;
extern int DAT_005b0234;
extern int DAT_005b0238;
extern char DAT_005b0240;
extern char DAT_005b0310;
extern short roll_y;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int DAT_0071b208;
extern int _DAT_005b0228;
extern char s_main_d_pcx_0071b25c[];
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_title_page(void);
int sprintf();

void next_title_picture(void)
{
    char the_filename[52];
    int color_8;
    int i;
    int f;
    char *the_cursor;
    int j;
    int saved_9;
    int this_deadcopy;

    f = (int)(unsigned int)(unsigned short)roll_y;
    this_deadcopy = (int)(unsigned int)(unsigned char)DAT_005b0230;
    i = 5000;
    DAT_005b0238 = DAT_005b0238 + 1;
    if (DAT_005b0238 >= 3) {
        DAT_005b0238 = 0;
        sprintf(the_filename, s_main_d_pcx_0071b25c, DAT_0071b208);
        if (DAT_0071b208 == 1) {
            load_backdrop(the_filename, 4);
        }
        else {
            load_backdrop(the_filename, 0x14);
        }
        DAT_0071b208 = DAT_0071b208 + 1;
        if (0x14 < DAT_0071b208) {
            DAT_0071b208 = 1;
        }
        i = i + *(int *)(&DAT_005b0310 + DAT_005b022c * 4);
        f = 0x14;
        f = f + ((0xe - *(int *)(&DAT_005b0240 + DAT_005b022c * 4)) / 2) * 0x17;
        for (j = 0; j < *(int *)(&DAT_005b0240 + DAT_005b022c * 4); j = j + 1, i = i + 1) {
            LoadStringA(app_instance, i, &text_buffer, 0xff);
            the_cursor = &text_buffer;
            if (*the_cursor == '*') {
                color_8 = 0xe0;
                the_cursor = the_cursor + 1;
            }
            else {
                color_8 = 0xdc;
            }
            text_colour = 10;
            draw_centred_text(the_cursor, 0x142, f + 2, 9);
            text_colour = color_8;
            draw_centred_text(the_cursor, 0x140, f, 9);
            f = f + 0x20;
        }
        saved_9 = DAT_005b022c;
        DAT_005b022c = DAT_005b022c + 1;
        if ((&DAT_005b0234)[0] <= saved_9) {
            DAT_005b022c = 0;
            show_title_page();
        }
        else {
            show_area(0, 0, 0x280, 0x1cc);
        }
    }
    else {
        _DAT_005b0228 = _DAT_005b0228 - 1;
    }
}
