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
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
char * FUN_0040f7c0(int param_1, char *param_2);
int load_backdrop(char *param_1, unsigned int param_2);
int save_screen(void);
unsigned int helmet_number(int param_1);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
char * last_name(char *param_1);

void draw_scrutineering_page(void)
{
    struct {
        int temp;
        int row;
        int loop;
        unsigned char text[100];
    } f;

    f.row = 0;
    load_backdrop(s_im0013_3_pcx_00718b8c, 4);
    for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
        f.row = (int)race_finishers[f.loop].car;
        FUN_004a7e80((int)cars[f.row].team,
            cars[f.row].seat, f.loop, 0x7fff);
        f.temp = last_name(driver_name((int)cars[f.row].driver));
        text_colour = 10;
        draw_centred_text(f.temp, f.loop * 0xd6 + 0x72, 0xb, 9);
        text_colour = 0xdc;
        draw_centred_text(f.temp, f.loop * 0xd6 + 0x70, 9, 9);
        if (teams[cars[f.row].team].control == 1) {
            page_choice_1 = (int)cars[f.row].position;
        }
        text_colour = 0xb;
        draw_text(FUN_0040f7c0(f.loop + 1, f.text), f.loop * 0xd6 + 0x37, 0x19a, 9);
        load_file_block(s_helm1_edy_00718b9c, graphics_buffer, 0x1000, helmet_number((int)cars[f.row].driver));
        draw_picture(0, f.loop * 0xd6 + 0x78, 0x108, 0x40, 0x40, graphics_buffer);
    }
    page_choice_1 = page_choice_1 * 0xd6;
    page_choice_1 = page_choice_1 + 0x8c;
    save_screen();
    draw_picture(DAT_006610f8, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
}
