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
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern char s__d___2d___3d_0071b618[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
int text_width();
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int load_helmet(unsigned int param_1);
int FUN_004654a0(void);
int sprintf();
int strcpy();

void FUN_004fb680(void)
{
    struct {
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int local_fc;
        int iVar1;
        short *psVar2;
        unsigned short *local_f0;
        unsigned int local_ec;
        int col3;
        int col2;
        int col1;
        char local_dc [200];
        int local_14;
        int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } fr;

    fr.local_14 = 0x6e;
    fr.local_8 = 0x32;
    fr.local_c = 0x4b;
    fr.col1 = 0xb9;
    fr.col2 = 0xff;
    fr.col3 = 0x145;
    draw_page_background(0x5b);
    FUN_004654a0();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2321, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    fr.iVar1 = draw_text(fr.slot0, fr.local_8, 0x32, 4) + 10;
    LoadStringA(app_instance, 0x272c, &text_buffer, 0xff);
    fr.slot1 = &text_buffer;
    draw_text(fr.slot1, fr.iVar1, 0x32, 6);
    text_colour = 0xdc;
    fr.local_14 = fr.local_14 + 0x14;
    LoadStringA(app_instance, 0x272d, &text_buffer, 0xff);
    fr.slot2 = &text_buffer;
    draw_text(fr.slot2, fr.local_8, fr.local_14, 0);
    LoadStringA(app_instance, 0x272e, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_text(fr.slot3, fr.local_c, fr.local_14, 0);
    LoadStringA(app_instance, 0x272f, &text_buffer, 0xff);
    fr.slot4 = &text_buffer;
    draw_text(fr.slot4, fr.col1, fr.local_14, 0);
    LoadStringA(app_instance, 0x2730, &text_buffer, 0xff);
    fr.slot5 = &text_buffer;
    draw_text(fr.slot5, fr.col2, fr.local_14, 0);
    LoadStringA(app_instance, 0x2731, &text_buffer, 0xff);
    fr.slot6 = &text_buffer;
    draw_text(fr.slot6, fr.col3, fr.local_14, 0);
    fr.local_14 = fr.local_14 + 0x14;
    text_colour = 0xb;
    for (fr.local_fc = 0; fr.local_fc < teams[player_team].test_count;
        fr.local_fc = fr.local_fc + 1) {
        fr.psVar2 = (short *)(teams[player_team].tests[fr.local_fc].value);
        draw_number(fr.local_fc + 1, fr.local_8, fr.local_14, 0);
        draw_text(driver_name((int)*fr.psVar2), fr.local_c, fr.local_14, 0);
        draw_text((char *)fr.psVar2 + 2, fr.col1, fr.local_14, 0);
        if ((*(unsigned short *)((char *)fr.psVar2 + 0x2a) == 0) || (*(short *)((char *)fr.psVar2 + 0x12) == 9999)) {
            LoadStringA(app_instance, 0x272b, &text_buffer, 0xff);
            fr.slot7 = &text_buffer;
            strcpy(fr.local_dc, fr.slot7);
            draw_text(fr.local_dc, fr.col3, fr.local_14, 0);
            fr.local_14 = fr.local_14 + 0x10;
        }
        else {
            sprintf(fr.local_dc, s__d___2d___3d_0071b618, (int)*(short *)((char *)fr.psVar2 + 0x12),
                (int)*(short *)((char *)fr.psVar2 + 0x14), (int)*(short *)((char *)fr.psVar2 + 0x16));
            draw_text(fr.local_dc, fr.col2, fr.local_14, 0);
            fr.local_f0 = (unsigned short *)((char *)fr.psVar2 + 0x1a);
            if (teams[player_team].test_count - 1 == fr.local_fc) {
                fr.local_ec = (unsigned int)*(unsigned char *)((char *)fr.psVar2 + 0xc);
                load_helmet((int)*fr.psVar2);
                draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
                text_colour = 0xb;
                draw_text(driver_name((int)*fr.psVar2), 0x212 - text_width(driver_name((int)*fr.psVar2), 0), 0x2d, 0);
            }
            else {
                fr.local_ec = 1;
            }
            for (fr.local_10 = 0; fr.local_10 < ((int)fr.local_ec + 0); fr.local_10 = fr.local_10 + 1) {
                LoadStringA(app_instance, (unsigned int)*fr.local_f0, &text_buffer, 0xff);
                fr.slot8 = &text_buffer;
                sprintf(fr.local_dc, fr.slot8, (&PTR_s_Electrical_System_0071d330)[(short)fr.local_f0[1]]);
                draw_text(fr.local_dc, fr.col3, fr.local_14, 0);
                fr.local_f0 = fr.local_f0 + 2;
                fr.local_14 = fr.local_14 + 0x10;
            }
        }
        fr.local_14 = fr.local_14 + 2;
    }
}
