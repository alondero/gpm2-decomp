// MATCH: exact
// Oracle function at virtual address 0x00424d80.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern char DAT_006e9328;
extern int app_instance;
extern char DAT_00715f00;
extern int control_count;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int refresh_area(int a1, int a2, int a3, int a4);
int FUN_00450160(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);
char *prefixed_money_text(int param_1, int param_2);
int last_name(int param_1);
int rand();
int sprintf();

void FUN_00424d80(int param_1, unsigned int param_2, unsigned int param_3)
{
    struct {
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        unsigned char *local_d8;
        char cVar1;
        int iVar2;
        char local_cc [200];
    } fr;

    fr.cVar1 = (char)((rand() << 2) / 0x7fff);
    if (param_1 == -1 || param_1 == 0x47) {
        return;
    }
    if (param_1 == 0x48) {
        return;
    }
    text_colour = 100;
    fr.iVar2 = draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x1e
        , DAT_006b742c + 0xf, 0);
    LoadStringA(app_instance, 0x197b, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    sprintf(fr.local_cc, fr.slot0, prefixed_money_text(&DAT_00715f00, param_2), param_3);
    DAT_006b742c = DAT_006b742c + 0xf;
    draw_text(fr.local_cc, fr.iVar2 + 10, DAT_006b742c, 0);
    text_colour = 0xb;
    switch(DAT_006e9328) {
    case 4:
        fr.local_d8 = &designer_names + (char)designers[page_choice_1].id * 0x14;
        break;
    case 5:
        fr.local_d8 = &engineer_names + (char)engineers[page_choice_1].id * 0x14;
        break;
    case 6:
        fr.local_d8 = &mechanic_names + (char)mechanics[page_choice_1].id * 0x14;
        break;
    case 7:
        fr.local_d8 = &commercial_manager_names + (char)commercial_managers[page_choice_1].id * 0x14;
        break;
    }
    fr.local_d8 = (unsigned char *)last_name((int)fr.local_d8);
    fr.iVar2 = draw_text(fr.local_d8, 0x1e, DAT_006b742c + 0xf, 0);
    switch(param_1) {
    case 0xe:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x2cc, &text_buffer, 0xff);
        fr.slot1 = &text_buffer;
        draw_text(fr.slot1, fr.iVar2 + 10, DAT_006b742c, 0);
        break;
    default:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, (int)fr.cVar1 + (param_1 * 1 - 1) * 4 + 0x2ef, &text_buffer, 0xff);
        fr.slot2 = &text_buffer;
        draw_text(fr.slot2, fr.iVar2 + 10, DAT_006b742c, 0);
        break;
    }
    switch(param_1) {
    case 4:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x197c, &text_buffer, 0xff);
        fr.slot3 = &text_buffer;
        draw_text(fr.slot3, fr.iVar2 + 10, DAT_006b742c, 0);
        break;
    case 6:
        switch(fr.cVar1) {
        case 0:
        case 1:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197d, &text_buffer, 0xff);
            fr.slot4 = &text_buffer;
            draw_text(fr.slot4, fr.iVar2 + 10, DAT_006b742c, 0);
            break;
        case 2:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197e, &text_buffer, 0xff);
            fr.slot5 = &text_buffer;
            draw_text(fr.slot5, fr.iVar2 + 10, DAT_006b742c, 0);
            break;
        default:
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x197f, &text_buffer, 0xff);
            fr.slot6 = &text_buffer;
            draw_text(fr.slot6, fr.iVar2 + 10, DAT_006b742c, 0);
            break;
        }
        break;
    default:
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1980, &text_buffer, 0xff);
        fr.slot7 = &text_buffer;
        draw_text(fr.slot7, fr.iVar2 + 10, DAT_006b742c, 0);
        break;
    }
    if (page_choice_2 == 1) {
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1981, &text_buffer, 0xff);
        fr.slot8 = &text_buffer;
        draw_text(fr.slot8, fr.iVar2 + 10, DAT_006b742c, 0);
        DAT_006b742c = DAT_006b742c + 0xf;
        LoadStringA(app_instance, 0x1982, &text_buffer, 0xff);
        fr.slot9 = &text_buffer;
        draw_text(fr.slot9, fr.iVar2 + 10, DAT_006b742c, 0);
        FUN_00450160(control_count - 1, 0);
        FUN_00451620(control_count - 1, 1);
        control_count = DAT_006ba6e4 - 5;
        refresh_area(0, 0x122, 0x280, 0x1cc);
    }
    refresh_area(0x1e, 0xfa, 0x1c2, 0x1ea);
}
