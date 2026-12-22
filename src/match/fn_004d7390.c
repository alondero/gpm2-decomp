// MATCH: exact
// Oracle function at virtual address 0x004d7390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int count_mail_of_kind(int team, int kind);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void draw_mail_list_page(void)
{
    int title_9;
    int i;
    int label_l;
    int text_7;
    int text_6;
    int text_8;
    int format_2;
    int cccc;
    char text [300];

    i = 1;
    draw_page_background(0x1d);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x92c, &title_buffer, 0xff);
    title_9 = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    label_l = (int)&text_buffer;
    draw_text_pair(label_l, title_9, 0x5f, 0x38);
    text_colour = 100;
    LoadStringA(app_instance, 0x92a, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x5f, 0x4b, 0);
    text_colour = 0xb;
    for (; i < 0xf; i = i + 1) {
        cccc = count_mail_of_kind((int)player_team, i);
        if (cccc == 0) {
            LoadStringA(app_instance, 0x9f6, &text_buffer, 0xff);
            text_7 = (int)&text_buffer;
            strcpy(text, text_7);
        }
        else {
            LoadStringA(app_instance, 0x9f7, &text_buffer, 0xff);
            format_2 = (int)&text_buffer;
            sprintf(text, format_2, cccc);
        }
        LoadStringA(app_instance, i + 0x77, &text_buffer, 0xff);
        text_8 = (int)&text_buffer;
        draw_text(text_8, 0x5f, i * 0x10 + 0x50, 0);
        draw_text(text, 0x14a, i * 0x10 + 0x50, 0);
    }
}
