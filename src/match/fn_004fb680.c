// MATCH: exact
// Oracle function at virtual address 0x004fb680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern unsigned char *component_names;
extern char s__d___2d___3d_0071b618[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int text_width();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(unsigned int driver);
int draw_page_title(void);
int sprintf();
int strcpy();

void draw_test_report_page(void)
{
    char *slot8_4;
    char *slot7_4;
    char *slot6_4;
    char *slot5_4;
    char *slot4_4;
    char *slot3_4;
    char *slot2_4;
    char *slot1_4;
    char *slot0_4;
    int m;
    int k;
    short *psVar2;
    unsigned short *local_2;
    unsigned int local_1;
    int col3_3;
    int col2_3;
    int col1_3;
    char the_text[200];
    int i;
    int g;
    unsigned int the_x;
    unsigned int x_3;

    i = 0x6e;
    x_3 = 0x32;
    the_x = 0x4b;
    col1_3 = 0xb9;
    col2_3 = 0xff;
    col3_3 = 0x145;
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2321, &text_buffer, 0xff);
    slot0_4 = &text_buffer;
    k = draw_text(slot0_4, x_3, 0x32, 4) + 10;
    LoadStringA(app_instance, 0x272c, &text_buffer, 0xff);
    slot1_4 = &text_buffer;
    draw_text(slot1_4, k, 0x32, 6);
    text_colour = 0xdc;
    i = i + 0x14;
    LoadStringA(app_instance, 0x272d, &text_buffer, 0xff);
    slot2_4 = &text_buffer;
    draw_text(slot2_4, x_3, i, 0);
    LoadStringA(app_instance, 0x272e, &text_buffer, 0xff);
    slot3_4 = &text_buffer;
    draw_text(slot3_4, the_x, i, 0);
    LoadStringA(app_instance, 0x272f, &text_buffer, 0xff);
    slot4_4 = &text_buffer;
    draw_text(slot4_4, col1_3, i, 0);
    LoadStringA(app_instance, 0x2730, &text_buffer, 0xff);
    slot5_4 = &text_buffer;
    draw_text(slot5_4, col2_3, i, 0);
    LoadStringA(app_instance, 0x2731, &text_buffer, 0xff);
    slot6_4 = &text_buffer;
    draw_text(slot6_4, col3_3, i, 0);
    i = i + 0x14;
    text_colour = 0xb;
    for (m = 0; m < teams[player_team].test_count;
        m = m + 1) {
        psVar2 = (short *)(teams[player_team].tests[m].value);
        draw_number(m + 1, x_3, i, 0);
        draw_text(driver_name((int)*psVar2), the_x, i, 0);
        draw_text((char *)psVar2 + 2, col1_3, i, 0);
        if ((*(unsigned short *)((char *)psVar2 + 0x2a) == 0) || (*(short *)((char *)psVar2 + 0x12) == 9999)) {
            LoadStringA(app_instance, 0x272b, &text_buffer, 0xff);
            slot7_4 = &text_buffer;
            strcpy(the_text, slot7_4);
            draw_text(the_text, col3_3, i, 0);
            i = i + 0x10;
        }
        else {
            sprintf(the_text, s__d___2d___3d_0071b618, (int)*(short *)((char *)psVar2 + 0x12),
                (int)*(short *)((char *)psVar2 + 0x14), (int)*(short *)((char *)psVar2 + 0x16));
            draw_text(the_text, col2_3, i, 0);
            local_2 = (unsigned short *)((char *)psVar2 + 0x1a);
            if (teams[player_team].test_count - 1 == m) {
                local_1 = (unsigned int)*(unsigned char *)((char *)psVar2 + 0xc);
                load_helmet((int)*psVar2);
                draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
                text_colour = 0xb;
                draw_text(driver_name((int)*psVar2), 0x212 - text_width(driver_name((int)*psVar2), 0), 0x2d, 0);
            }
            else {
                local_1 = 1;
            }
            for (g = 0; g < ((int)local_1 + 0); g = g + 1) {
                LoadStringA(app_instance, (unsigned int)*local_2, &text_buffer, 0xff);
                slot8_4 = &text_buffer;
                sprintf(the_text, slot8_4, (&component_names)[(short)local_2[1]]);
                draw_text(the_text, col3_3, i, 0);
                local_2 = local_2 + 2;
                i = i + 0x10;
            }
        }
        i = i + 2;
    }
}
