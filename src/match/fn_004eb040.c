// MATCH: exact
// Oracle function at virtual address 0x004eb040.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "result.h"
#include "team.h"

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
extern unsigned char roll_row;
extern unsigned char last_grand_prix;
extern int roll_y;
extern unsigned char roll_length;
extern short finisher_count;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern unsigned int results_roll_step;
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int upper_case(unsigned char *text);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
char * last_name(char *name);
int strcpy();

void network_results_roll_step(void)
{
    int this_participant;
    int i;
    int this_footer1;
    int the_counter;
    char the_text[52];
    int index_6;
    int this_record;
    int this_footer2;
    char *the_name;
    int this_width;

    i = roll_y;
    index_6 = (int)(unsigned char)roll_row;
    results_roll_step++;
    if ((int)results_roll_step < 3) {
        goto function_done;
    counter_dead_jump:
        goto counter_reset_done;
    }
    results_roll_step = 0;
counter_reset_done:
    restore_screen();
    if (0x1a < roll_length) {
        roll_length = 0x1a;
    }
    roll_length = (finisher_count * 1) < (int)(unsigned int)roll_length ? (finisher_count * 1) : (int)(unsigned int)roll_length;
    if ((int)(unsigned char)roll_length == index_6) {
        roll_row = 0;
        index_6 = (int)(unsigned char)roll_row;
    }
    i = 0x46;
    for (the_counter = 0; the_counter < 8; the_counter = the_counter + 1) {
        if ((int)(unsigned char)roll_length > index_6) {
            this_participant = (int)race_results[index_6].driver;
            this_record = (int)race_results[index_6].team;
            if (race_results[index_6].team != -1) {
                this_participant = (int)race_results[index_6].driver;
                this_record = (int)race_results[index_6].team;
                the_name = last_name(driver_name(this_participant));
                draw_picture(index_6, 0x32, i - 3, 0x21, 0x21, scratch_buffer);
                draw_picture(teams[this_record].livery, 0x136, i, 0x80, 0x1e, graphics_buffer);
                i = i + 3;
                if (teams[this_record].control == 1) {
                    draw_aligned_text(the_name, 0x82, i, 0xe0, 0, 0);
                }
                else {
                    draw_aligned_text(the_name, 0x82, i, 0xdc, 0, 0);
                }
                draw_aligned_text(&team_names + (unsigned int)teams[this_record].name * 0x14, 0x1cc, i,
                    0xe0, 0, 0);
                i = i + 0x20;
                index_6 = index_6 + 1;
                roll_row++;
            }
            else {
                roll_row = 0;
            }
        }
        else {
            roll_row = 0;
        }
    }
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    strcpy(the_text, &last_grand_prix);
    upper_case(the_text);
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    this_footer1 = (int)&text_buffer;
    this_width = draw_aligned_text(this_footer1, 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(the_text, this_width, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x7d2, &text_buffer, 0xff);
    this_footer2 = (int)&text_buffer;
    this_width = draw_aligned_text(this_footer2, 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(the_text, this_width, 0x19, 0xe0, 0, 0);
    show_area(0, 0, 0x280, 0x1e0);
function_done:
    ;
}
