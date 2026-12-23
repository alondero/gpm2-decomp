// MATCH: exact
// Oracle function at virtual address 0x004e4fb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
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
    short *high_score;
    int columns[7];
    int line_y;
    int lowest_k;
    int j;

    columns[0] = 0x28;
    columns[1] = 0x50;
    columns[2] = 0xbe;
    columns[3] = 0x136;
    columns[4] = 0x17c;
    columns[5] = 0x1c2;
    columns[6] = 0x208;
    draw_page_background(0x69);
    if (page_context != 0) {
        draw_title_text(app_title);
    }
    line_y = 0x50;
    text_colour = 0xb;
    i = draw_text(load_text(0x3b7c), columns[0], line_y, 4);
    draw_text(load_text(0x3b7b), i + 4, line_y, 6);
    line_y = line_y + 0x17;
    text_colour = 0xdc;
    for (j = 0; j < 7; j = j + 1) {
        draw_text(load_text(j + 0x3b74), columns[j], line_y, 0);
    }
    high_score = &high_scores;
    text_colour = 0xb;
    load_file("records.dat", &high_scores, 0x3c2);
    lowest_k = (int)high_score_count;
    if (0xf < lowest_k) {
        lowest_k = 0xf;
    }
    for (j = 0; j < lowest_k; j = j + 1) {
        line_y = line_y + 0x11;
        draw_number((int)*high_score, columns[0], line_y, 0);
        draw_text(high_score + 1, columns[1], line_y, 0);
        draw_text(high_score + 0xb, columns[2], line_y, 0);
        draw_number(high_score[0x15] + 1, columns[3], line_y, 0);
        draw_number((int)high_score[0x16], columns[4], line_y, 0);
        draw_number((int)high_score[0x17], columns[5], line_y, 0);
        draw_text(high_score + 0x18, columns[6], line_y, 0);
        high_score = high_score + 0x1e;
    }
}
