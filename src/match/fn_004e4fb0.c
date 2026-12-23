// MATCH: exact
// Oracle function at virtual address 0x004e4fb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern char high_scores;
extern short high_score_count;
extern short page_context;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char app_title[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_title_text(unsigned int text);

void draw_high_scores_page(void)
{
    int i;
    short *local_1;
    int local_24[8];
    int lowest_k;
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
        draw_title_text(app_title);
    }
    local_24[7] = 0x50;
    text_colour = 0xb;
    i = draw_text(load_text(0x3b7c), local_24[0], local_24[7], 4);
    draw_text(load_text(0x3b7b), i + 4, local_24[7], 6);
    local_24[7] = local_24[7] + 0x17;
    text_colour = 0xdc;
    for (j = 0; j < 7; j = j + 1) {
        draw_text(load_text(j + 0x3b74), local_24[j], local_24[7], 0);
    }
    local_1 = &high_scores;
    text_colour = 0xb;
    load_file("records.dat", &high_scores, 0x3c2);
    lowest_k = (int)high_score_count;
    if (0xf < lowest_k) {
        lowest_k = 0xf;
    }
    for (j = 0; j < lowest_k + 0; j = j + 1) {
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
