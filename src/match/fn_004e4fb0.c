// MATCH: exact
// Oracle function at virtual address 0x004e4fb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005be7c0;
extern short DAT_005beb80;
extern short page_context;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_records_dat_0071abb0[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int FUN_00465570(unsigned int text);

void draw_high_scores_page(void)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int local_34;
        int i;
        int x;
        short *local_28;
        int local_24[8];
    } s;

    s.local_24[0] = 0x28;
    s.local_24[1] = 0x50;
    s.local_24[2] = 0xbe;
    s.local_24[3] = 0x136;
    s.local_24[4] = 0x17c;
    s.local_24[5] = 0x1c2;
    s.local_24[6] = 0x208;
    draw_page_background(0x69);
    if (page_context != 0) {
        FUN_00465570(s_Grand_Prix_Manager_2_00715030);
    }
    s.local_24[7] = 0x50;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b7c, &text_buffer, 0xff);
    s.text_3 = (int)&text_buffer;
    s.x = draw_text(s.text_3, s.local_24[0], s.local_24[7], 4);
    LoadStringA(app_instance, 0x3b7b, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    draw_text(s.text_2, s.x + 4, s.local_24[7], 6);
    s.local_24[7] = s.local_24[7] + 0x17;
    text_colour = 0xdc;
    for (s.i = 0; s.i < 7; s.i = s.i + 1) {
        LoadStringA(app_instance, s.i + 0x3b74, &text_buffer, 0xff);
        s.text = (int)&text_buffer;
        draw_text(s.text, s.local_24[s.i], s.local_24[7], 0);
    }
    s.local_28 = &DAT_005be7c0;
    text_colour = 0xb;
    load_file(s_records_dat_0071abb0, &DAT_005be7c0, 0x3c2);
    s.local_34 = (int)DAT_005beb80;
    if (0xf < s.local_34) {
        s.local_34 = 0xf;
    }
    for (s.i = 0; s.i < s.local_34 + 0; s.i = s.i + 1) {
        s.local_24[7] = s.local_24[7] + 0x11;
        draw_number((int)*s.local_28, s.local_24[0], s.local_24[7], 0);
        draw_text(s.local_28 + 1, s.local_24[1], s.local_24[7], 0);
        draw_text(s.local_28 + 0xb, s.local_24[2], s.local_24[7], 0);
        draw_number(s.local_28[0x15] + 1, s.local_24[3], s.local_24[7], 0);
        draw_number((int)s.local_28[0x16], s.local_24[4], s.local_24[7], 0);
        draw_number((int)s.local_28[0x17], s.local_24[5], s.local_24[7], 0);
        draw_text(s.local_28 + 0x18, s.local_24[6], s.local_24[7], 0);
        s.local_28 = s.local_28 + 0x1e;
    }
}
