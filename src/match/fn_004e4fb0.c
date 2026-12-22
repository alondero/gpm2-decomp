// MATCH: exact
// Oracle function at virtual address 0x004e4fb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char high_scores;
extern short high_score_count;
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
int draw_title_text(unsigned int text);

void draw_high_scores_page(void)
{
    int i;
    int text_5;
    int text_4;
    short *local_1;
    int local_24[8];
    int text_3;
    int local_34;
    int j;

    local_24[0] = 0x28;
    local_24[1] = 0x50;
    local_24[2] = 0xbe;
    local_24[3] = 0x136;
    local_24[4] = 0x17c;
    local_24[5] = 0x1c2;
    local_24[6] = 0x208;
    draw_page_background(0x69);
    if (page_context != 0) {
        draw_title_text(s_Grand_Prix_Manager_2_00715030);
    }
    local_24[7] = 0x50;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b7c, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    i = draw_text(text_3, local_24[0], local_24[7], 4);
    LoadStringA(app_instance, 0x3b7b, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, i + 4, local_24[7], 6);
    local_24[7] = local_24[7] + 0x17;
    text_colour = 0xdc;
    for (j = 0; j < 7; j = j + 1) {
        LoadStringA(app_instance, j + 0x3b74, &text_buffer, 0xff);
        text_5 = (int)&text_buffer;
        draw_text(text_5, local_24[j], local_24[7], 0);
    }
    local_1 = &high_scores;
    text_colour = 0xb;
    load_file(s_records_dat_0071abb0, &high_scores, 0x3c2);
    local_34 = (int)high_score_count;
    if (0xf < local_34) {
        local_34 = 0xf;
    }
    for (j = 0; j < local_34 + 0; j = j + 1) {
        local_24[7] = local_24[7] + 0x11;
        draw_number((int)*local_1, local_24[0], local_24[7], 0);
        draw_text(local_1 + 1, local_24[1], local_24[7], 0);
        draw_text(local_1 + 0xb, local_24[2], local_24[7], 0);
        draw_number(local_1[0x15] + 1, local_24[3], local_24[7], 0);
        draw_number((int)local_1[0x16], local_24[4], local_24[7], 0);
        draw_number((int)local_1[0x17], local_24[5], local_24[7], 0);
        draw_text(local_1 + 0x18, local_24[6], local_24[7], 0);
        local_1 = local_1 + 0x1e;
    }
}
