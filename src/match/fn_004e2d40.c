// MATCH: exact
// Oracle function at virtual address 0x004e2d40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern short page_context;
extern int page_choice_2;
extern short race_index;
extern char DAT_0069f3e2;
extern unsigned char season_number;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_vertical_text(char *text, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line();
int draw_page_background(char background);
int points_in_season(int team, int season);
int draw_3d_bar(int x, int y, int width, int height, int depth_x, int depth_y, int front_colour, int side_colour, int top_colour);
int sprintf();
int strcpy();

void draw_achievement_graph_page(void)
{
    char *slot6_4;
    int unused_41;
    char *slot3_3;
    unsigned int local_12;
    unsigned int the_barheight;
    unsigned int scaledmax_4;
    int loop_k;
    int this_drivers;
    char *slot2_3;
    char *slot7_5;
    int rowy_a;
    char *slot5_4;
    char *slot4_4;
    char text_j[92];
    unsigned int helper_2;
    unsigned int the_widtharea;
    int the_xbase;
    unsigned int maxval_6;
    unsigned int local_8;
    unsigned int this_step;
    char *slot1_3;
    int the_ybase;
    char *slot0_2;

    the_xbase = 0x1e;
    loop_k = 0;
    local_12 = 0;
    the_widtharea = 0x10e;
    the_ybase = 0x163;
    unused_41 = 0x41;
    helper_2 = 0;
    maxval_6 = 0;
    draw_page_background(0x3e);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b08, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text(slot0_2, 0x3c, 0x2b, 4);
    this_drivers = (unsigned int)season_number;
    if ((race_index == 0) && (page_context == 10)) {
        this_drivers = this_drivers + 1;
    }
    if (page_choice_2 == 0) {
        local_8 = 0x10;
        rowy_a = the_ybase;
        text_colour = 0xb;
        for (loop_k = 0x10; 0 < loop_k; loop_k = loop_k - 1) {
            switch (loop_k) {
            case 1:
                LoadStringA(app_instance, 0x105e, &text_buffer, 0xff);
                slot1_3 = &text_buffer;
                strcpy(text_j, slot1_3);
                break;
            case 2:
                LoadStringA(app_instance, 0x105f, &text_buffer, 0xff);
                slot2_3 = &text_buffer;
                strcpy(text_j, slot2_3);
                break;
            case 3:
                LoadStringA(app_instance, 0x1060, &text_buffer, 0xff);
                slot3_3 = &text_buffer;
                strcpy(text_j, slot3_3);
                break;
            default:
                LoadStringA(app_instance, 0x1061, &text_buffer, 0xff);
                slot4_4 = &text_buffer;
                sprintf(text_j, slot4_4, loop_k);
                break;
            }
            draw_line(draw_text(text_j, the_xbase, rowy_a - 8, 0) + 2, rowy_a + 1, 0x3c, rowy_a + 1, 10);
            rowy_a = rowy_a - 0x10;
        }
    }
    else {
        for (loop_k = 0; loop_k < this_drivers; loop_k = loop_k + 1) {
            if ((int)maxval_6 < points_in_season((int)player_team, loop_k)) {
                maxval_6 = points_in_season((int)player_team, loop_k);
            }
        }
        local_8 = maxval_6;
        if ((maxval_6 / 10) * 10 != maxval_6) {
            maxval_6 = ((maxval_6 / 10) + 1) * 10;
        }
        maxval_6 = maxval_6 / 10;
        if ((maxval_6 / 10) * 10 != maxval_6) {
            maxval_6 = ((maxval_6 / 10) + 1) * 10;
        }
        this_step = maxval_6 <= 1 ? 1 : maxval_6;
        scaledmax_4 = this_step * 10;
        rowy_a = the_ybase;
        the_widtharea = 0xfd;
        text_colour = 0xb;
        for (loop_k = 0; loop_k < 0xb; loop_k = loop_k + 1) {
            draw_line(draw_number(loop_k * this_step, the_xbase, rowy_a - 8, 0) + 2, rowy_a + 1, the_xbase + 0x1e, rowy_a + 1, 10);
            rowy_a = rowy_a - 0x19;
        }
    }
    draw_line(the_xbase + 0x1e, the_ybase + 1, 0x23f, the_ybase + 1, 10);
    draw_line(the_xbase + 0x1e, the_ybase - the_widtharea, the_xbase + 0x1e, the_ybase + 1, 10);
    for (loop_k = 0; loop_k < this_drivers; loop_k = loop_k + 1) {
        if (page_choice_2 == 0) {
            the_barheight = (0xf - *(short *)((unsigned char (*)[0x1c])(&DAT_0069f3e2 + player_team * 0xe78))[loop_k]) * 0x10;
        }
        else {
            helper_2 = points_in_season((int)player_team, loop_k);
            the_barheight = (the_widtharea * helper_2) / scaledmax_4;
        }
        draw_3d_bar(loop_k * 0x23 + 0x3c, the_ybase, 0x1e, -the_barheight, 8, 0xc, 0xdc, 0xca, 0xbc);
        sprintf(text_j, "%d", loop_k + 0x7cc);
        draw_vertical_text(text_j, loop_k * 0x23 + 0x43, 0x168, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1062, &text_buffer, 0xff);
    slot5_4 = &text_buffer;
    draw_text(slot5_4, 300, 400, 0);
    text_colour = 0xdc;
    if (page_choice_2 == 0) {
        LoadStringA(app_instance, 0x1063, &text_buffer, 0xff);
        slot6_4 = &text_buffer;
        draw_text(slot6_4, 0x3c, 0x46, 0);
    }
    else {
        LoadStringA(app_instance, 0x1064, &text_buffer, 0xff);
        slot7_5 = &text_buffer;
        draw_text(slot7_5, 0x3c, 0x46, 0);
    }
}
