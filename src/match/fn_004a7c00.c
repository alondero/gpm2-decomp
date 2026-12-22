// MATCH: exact
// Oracle function at virtual address 0x004a7c00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"
#include "team.h"

extern unsigned char DAT_006610f8;
extern unsigned int page_choice_1;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int scratch_buffer;
extern char s_helm1_edy_00718b9c[];
extern char s_im0013_3_pcx_00718b8c[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
char * FUN_0040f7c0(int param_1, char *text);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
unsigned int helmet_number(int driver);
int draw_team_car(int team, int seat, int place, unsigned int flags);
char * last_name(char *name);

void draw_scrutineering_page(void)
{
    unsigned char this_text[100];
    int the_row;
    int this_loop;
    int the_temp;

    the_row = 0;
    load_backdrop(s_im0013_3_pcx_00718b8c, 4);
    for (this_loop = 0; this_loop < 3; this_loop = this_loop + 1) {
        the_row = (int)race_finishers[this_loop].car;
        draw_team_car((int)cars[the_row].team,
            cars[the_row].seat, this_loop, 0x7fff);
        the_temp = last_name(driver_name((int)cars[the_row].driver));
        text_colour = 10;
        draw_centred_text(the_temp, this_loop * 0xd6 + 0x72, 0xb, 9);
        text_colour = 0xdc;
        draw_centred_text(the_temp, this_loop * 0xd6 + 0x70, 9, 9);
        if (teams[cars[the_row].team].control == 1) {
            page_choice_1 = (int)cars[the_row].position;
        }
        text_colour = 0xb;
        draw_text(FUN_0040f7c0(this_loop + 1, this_text), this_loop * 0xd6 + 0x37, 0x19a, 9);
        load_file_block(s_helm1_edy_00718b9c, graphics_buffer, 0x1000, helmet_number((int)cars[the_row].driver));
        draw_picture(0, this_loop * 0xd6 + 0x78, 0x108, 0x40, 0x40, graphics_buffer);
    }
    page_choice_1 = page_choice_1 * 0xd6;
    page_choice_1 = page_choice_1 + 0x8c;
    save_screen();
    draw_picture(DAT_006610f8, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
}
