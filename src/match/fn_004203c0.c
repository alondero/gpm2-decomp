// MATCH: exact
// Oracle function at virtual address 0x004203c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"
#include "team.h"

extern int unused_0;
extern int page_choice_1;
extern char DAT_0069d240;
extern char DAT_0069d241;
extern char DAT_0069d244;
extern char DAT_0069d248;
extern char DAT_0069d24e;
extern char DAT_0069d250;
extern char DAT_0069d252;
extern unsigned char DAT_0069d254;
extern char mechanic_names;
extern char team_names;
extern char DAT_0069eb30;
extern char DAT_0069eb32;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2b5;
extern unsigned char DAT_0069f2d6;
extern unsigned char DAT_0069f2f7;
extern unsigned char DAT_0069f318;
extern char DAT_006ac4e0;
extern char DAT_006ac4e1;
extern char DAT_006ac4e4;
extern char DAT_006ac4e8;
extern char DAT_006ac4ee;
extern char DAT_006ac4f0;
extern char DAT_006ac4f2;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char engineer_names;
extern char DAT_006ad150;
extern char DAT_006ad151;
extern char DAT_006ad154;
extern char DAT_006ad158;
extern char DAT_006ad15e;
extern char DAT_006ad160;
extern char DAT_006ad162;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char designer_names;
extern char commercial_manager_names;
extern char DAT_006b3d30;
extern char DAT_006b3d31;
extern char DAT_006b3d34;
extern char DAT_006b3d38;
extern char DAT_006b3d3e;
extern char DAT_006b3d40;
extern char DAT_006b3d42;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern int DAT_006ba6e4;
extern char text_buffer;
extern char DAT_006daf00;
extern short player_team;
extern char text_colour;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int app_instance;
extern char DAT_00715e64;
extern char DAT_00715e68;
extern char DAT_00715e6c;
extern char DAT_00715e70;
extern char DAT_00715e74;
extern char DAT_00715e78;
extern char DAT_00715e7c;
extern char DAT_00715e80;
extern char DAT_00715e84;
extern char DAT_00715e88;
extern char DAT_00715e8c;
extern char DAT_00715e90;
extern char DAT_00715e94;
extern char DAT_00715e98;
extern char DAT_00715e9c;
extern char DAT_00715ea0;
extern char DAT_00715ea4;
extern char DAT_00715ea8;
extern char DAT_00715eac;
extern char DAT_00715eb0;
extern char DAT_00715eb4;
extern char DAT_00715eb8;
extern short current_year;
extern int control_count;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_Very_Low_0071cd88;
extern char s_compicon_edy_00715e54[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int FUN_00422870(void);
int FUN_00422940(void);
int FUN_00429f90(void);
int disable_control(int param_1);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004203c0(void)
{
    struct {
        char *slot56;
        char *slot55;
        char *slot54;
        char *slot53;
        char *slot52;
        char *slot51;
        char *slot50;
        char *slot49;
        char *slot48;
        char *slot47;
        char *slot46;
        char *slot45;
        char *slot44;
        char *slot43;
        char *slot42;
        char *slot41;
        char *slot40;
        char *slot39;
        char *slot38;
        char *slot37;
        char *slot36;
        char *slot35;
        char *slot34;
        char *slot33;
        char *slot32;
        char *slot31;
        char *slot30;
        char *slot29;
        char *slot28;
        char *slot27;
        char *slot26;
        char *slot25;
        char *slot24;
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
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
    } ii;
    int bb;
    int rr;
    unsigned char *ll;
    int oo;
    unsigned char ee [1024];
    int uu;
    int hh;
    unsigned int xx;
    int kk;
    unsigned int nn;
    int aa;
    char qq [160];
    int dd;
    int tt;
    int gg;
    int ww;
    int jj;
    unsigned int mm;
    char pp;

    pp = 0;
    xx = 0x153;
    nn = 0x24;
    gg = xx - nn;
    ww = 0;
    mm = 0x1d0;
    draw_page_background(7);
    FUN_00429f90();
    text_colour = 0xb;
    bb = 0;
    switch(DAT_006e9328) {
    case 4:
        oo = (int)(char)designers[page_choice_1].team;
        break;
    case 5:
        oo = (int)(char)engineers[page_choice_1].team;
        break;
    case 6:
        oo = (int)(char)mechanics[page_choice_1].team;
        break;
    case 7:
        oo = (int)(char)commercial_managers[page_choice_1].team;
        break;
    }
    if ((oo < 0xd) && (teams[oo].control != 2)) {
        load_file_block(s_compicon_edy_00715e54, ee, 0x400,
            teams[oo].logo
            );
        bb = 1;
    }
    if (bb) {
        draw_picture(0, 0x23a, 0x3c, 0x20, 0x20, ee);
    }
    draw_picture(0, 0x104, 0x3c, 0x20, 0x20, &DAT_006daf00);
    LoadStringA(app_instance, 0x26aa, &text_buffer, 0xff);
    ii.slot0 = &text_buffer;
    draw_panel_text(ii.slot0, mm, 0xf4, 0, 0xb);
    LoadStringA(app_instance, 0x26ac, &text_buffer, 0xff);
    ii.slot1 = &text_buffer;
    draw_panel_text(ii.slot1, mm, 0x105, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot2 = &text_buffer;
    draw_panel_text(ii.slot2, mm, 0x11f, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot3 = &text_buffer;
    jj = draw_panel_text(ii.slot3, mm, 0x138, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(app_instance, 0x26a7, &text_buffer, 0xff);
        ii.slot4 = &text_buffer;
        draw_panel_text(ii.slot4, jj + 2, 0x138, 0, 100);
        LoadStringA(app_instance, 0x26a8, &text_buffer, 0xff);
        ii.slot5 = &text_buffer;
        draw_panel_text(ii.slot5, mm, 0x14e, 0, 100);
    }
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    ii.slot6 = &text_buffer;
    draw_panel_text(ii.slot6, xx, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x268b, &text_buffer, 0xff);
    ii.slot7 = &text_buffer;
    uu = draw_panel_text(ii.slot7, xx, 0x68, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    ii.slot8 = &text_buffer;
    jj = draw_panel_text(ii.slot8, xx, 0x75, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    ii.slot9 = &text_buffer;
    tt = draw_panel_text(ii.slot9, xx, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x26ab, &text_buffer, 0xff);
    ii.slot10 = &text_buffer;
    hh = draw_panel_text(ii.slot10, 0x182, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, &text_buffer, 0xff);
    ii.slot11 = &text_buffer;
    rr = draw_panel_text(ii.slot11, 0x1f0, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    ii.slot12 = &text_buffer;
    dd = draw_panel_text(ii.slot12, xx, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot13 = &text_buffer;
    aa = draw_panel_text(ii.slot13, 0x1c4, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot14 = &text_buffer;
    kk = draw_panel_text(ii.slot14, xx, 0xb5, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
        ii.slot15 = &text_buffer;
        draw_panel_text(ii.slot15, kk + 5, 0xb5, 0, 100);
        LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
        ii.slot16 = &text_buffer;
        kk = draw_panel_text(ii.slot16, kk + 5, 0xc9, 0, 100);
    }
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    ii.slot17 = &text_buffer;
    draw_panel_text(ii.slot17, nn, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x268b, &text_buffer, 0xff);
    ii.slot18 = &text_buffer;
    uu = draw_panel_text(ii.slot18, nn, 0x68, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    ii.slot19 = &text_buffer;
    jj = draw_panel_text(ii.slot19, nn, 0x75, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    ii.slot20 = &text_buffer;
    tt = draw_panel_text(ii.slot20, nn, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x26ab, &text_buffer, 0xff);
    ii.slot21 = &text_buffer;
    hh = draw_panel_text(ii.slot21, 0x54, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, &text_buffer, 0xff);
    ii.slot22 = &text_buffer;
    rr = draw_panel_text(ii.slot22, 0xc3, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    ii.slot23 = &text_buffer;
    dd = draw_panel_text(ii.slot23, nn, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot24 = &text_buffer;
    aa = draw_panel_text(ii.slot24, 0x96, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot25 = &text_buffer;
    kk = draw_panel_text(ii.slot25, nn, 0xb5, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
        ii.slot26 = &text_buffer;
        draw_panel_text(ii.slot26, kk + 5, 0xb5, 0, 100);
        LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
        ii.slot27 = &text_buffer;
        kk = draw_panel_text(ii.slot27, kk + 5, 0xc9, 0, 100);
    }
    else {
        kk = kk + 0x7d;
    }
    hh = hh - 4;
    text_colour = 0xb;
    switch(DAT_006e9328) {
    case 4:
        draw_number(designers[DAT_006e8b04].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e64, designers[DAT_006e8b04].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e68, designers[DAT_006e8b04].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e6c, designers[DAT_006e8b04].salary, dd + 5,
            0x9c, 0);
        draw_number((int)designers[DAT_006e8b04].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)designers[DAT_006e8b04].ability], rr + 5, 0x83, 0
            );
        draw_text(&designer_names + (char)designers[DAT_006e8b04].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[designers[DAT_006e8b04].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1951, &text_buffer, 0xff);
        ii.slot28 = &text_buffer;
        draw_text(ii.slot28, uu + 5, 0x69, 0);
        draw_number((int)designers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)designers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        ll = &designer_names + (char)designers[page_choice_1].id * 0x14;
        draw_text(ll, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1fef, &text_buffer, 0xff);
            ii.slot29 = &text_buffer;
            sprintf(qq, ii.slot29,
                &team_names +
                (unsigned int)teams[(char)designers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)designers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x1950, &text_buffer, 0xff);
            ii.slot30 = &text_buffer;
            sprintf(qq, ii.slot30, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x1950, &text_buffer, 0xff);
            ii.slot31 = &text_buffer;
            sprintf(qq, ii.slot31,
                &team_names +
                (unsigned int)teams[(char)designers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1953, &text_buffer, 0xff);
        ii.slot32 = &text_buffer;
        sprintf(qq, ii.slot32, (int)current_year);
        draw_text(qq, nn, 0x51, 6);
        LoadStringA(app_instance, 0x1953, &text_buffer, 0xff);
        ii.slot33 = &text_buffer;
        sprintf(qq, ii.slot33, current_year + 1);
        draw_text(qq, xx, 0x51, 6);
        draw_money(&DAT_00715e70, designers[page_choice_1].salary,
            dd + gg + 5, 0x9c, 0);
        draw_number(designers[page_choice_1].contract_length, aa + gg + 5, 0x9c, 0
            );
        draw_money(&DAT_00715e74, designers[page_choice_1].race_bonus,
            kk + gg + 6, 0xb5, 0);
        draw_money(&DAT_00715e78, designers[page_choice_1].championship_bonus,
            kk + gg + 6, 0xc9, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[designers[page_choice_1].morale],
            hh + gg + 5, 0x83, 0);
        if (teams[player_team].staff_talks[0][page_choice_1] == 3) {
            pp = 1;
        }
        break;
    case 5:
        draw_number(engineers[DAT_006e8b04].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e7c, engineers[DAT_006e8b04].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e80, engineers[DAT_006e8b04].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e84, engineers[DAT_006e8b04].salary, dd + 5,
            0x9c, 0);
        draw_number((int)engineers[DAT_006e8b04].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)engineers[DAT_006e8b04].ability], rr + 5, 0x83, 0
            );
        draw_text(&engineer_names + (char)engineers[DAT_006e8b04].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[engineers[DAT_006e8b04].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1956, &text_buffer, 0xff);
        ii.slot34 = &text_buffer;
        draw_text(ii.slot34, uu + 5, 0x68, 0);
        draw_number((int)engineers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)engineers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        ll = &engineer_names + (char)engineers[page_choice_1].id * 0x14;
        draw_text(ll, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff0, &text_buffer, 0xff);
            ii.slot35 = &text_buffer;
            sprintf(qq, ii.slot35,
                &team_names +
                (unsigned int)teams[(char)engineers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)engineers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x1955, &text_buffer, 0xff);
            ii.slot36 = &text_buffer;
            sprintf(qq, ii.slot36, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x1955, &text_buffer, 0xff);
            ii.slot37 = &text_buffer;
            sprintf(qq, ii.slot37,
                &team_names +
                (unsigned int)teams[(char)engineers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1958, &text_buffer, 0xff);
        ii.slot38 = &text_buffer;
        sprintf(qq, ii.slot38, (int)current_year);
        draw_text(qq, nn, 0x51, 6);
        LoadStringA(app_instance, 0x1958, &text_buffer, 0xff);
        ii.slot39 = &text_buffer;
        sprintf(qq, ii.slot39, current_year + 1);
        draw_text(qq, xx, 0x51, 6);
        draw_money(&DAT_00715e88, engineers[page_choice_1].salary,
            dd + gg + 5, 0x9c, 0);
        draw_number(engineers[page_choice_1].contract_length, aa + gg + 5, 0x9c, 0
            );
        draw_money(&DAT_00715e8c, engineers[page_choice_1].race_bonus,
            kk + gg + 5, 0xb5, 0);
        draw_money(&DAT_00715e90, engineers[page_choice_1].championship_bonus,
            kk + gg + 5, 0xc9, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[engineers[page_choice_1].morale],
            hh + gg + 5, 0x83, 0);
        if (teams[player_team].staff_talks[2][page_choice_1] == 3) {
            pp = 1;
        }
        break;
    case 6:
        draw_number(mechanics[DAT_006e8b04].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e94, mechanics[DAT_006e8b04].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e98, mechanics[DAT_006e8b04].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e9c, mechanics[DAT_006e8b04].salary, dd + 5,
            0x9c, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[mechanics[DAT_006e8b04].morale],
            hh + 5, 0x83, 0);
        draw_number((int)mechanics[DAT_006e8b04].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)mechanics[DAT_006e8b04].ability], rr + 5, 0x83, 0
            );
        draw_text(&mechanic_names + (char)mechanics[DAT_006e8b04].id * 0x14, jj + 5, 0x75
            , 0);
        LoadStringA(app_instance, 0x195b, &text_buffer, 0xff);
        ii.slot40 = &text_buffer;
        draw_text(ii.slot40, uu + 5, 0x68, 0);
        draw_number((int)mechanics[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)mechanics[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        ll = &mechanic_names + (char)mechanics[page_choice_1].id * 0x14;
        draw_text(ll, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff1, &text_buffer, 0xff);
            ii.slot41 = &text_buffer;
            sprintf(qq, ii.slot41,
                &team_names +
                (unsigned int)teams[(char)mechanics[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)mechanics[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x195a, &text_buffer, 0xff);
            ii.slot42 = &text_buffer;
            sprintf(qq, ii.slot42, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x195a, &text_buffer, 0xff);
            ii.slot43 = &text_buffer;
            sprintf(qq, ii.slot43,
                &team_names +
                (unsigned int)teams[(char)mechanics[page_choice_1].team].name * 0x14
                );
        }
        draw_text(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x195d, &text_buffer, 0xff);
        ii.slot44 = &text_buffer;
        sprintf(qq, ii.slot44, (int)current_year);
        draw_text(qq, nn, 0x51, 6);
        LoadStringA(app_instance, 0x195d, &text_buffer, 0xff);
        ii.slot45 = &text_buffer;
        sprintf(qq, ii.slot45, current_year + 1);
        draw_text(qq, xx, 0x51, 6);
        draw_money(&DAT_00715ea0, mechanics[page_choice_1].salary,
            dd + gg + 5, 0x9c, 0);
        draw_number(mechanics[page_choice_1].contract_length, aa + gg + 5, 0x9c, 0
            );
        draw_money(&DAT_00715ea4, mechanics[page_choice_1].race_bonus,
            kk + gg + 5, 0xb5, 0);
        draw_money(&DAT_00715ea8, mechanics[page_choice_1].championship_bonus,
            kk + gg + 5, 0xc9, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[mechanics[page_choice_1].morale],
            hh + gg + 6, 0x83, 0);
        if (teams[player_team].staff_talks[1][page_choice_1] == 3) {
            pp = 1;
        }
        break;
    case 7:
        FUN_00422870();
        FUN_00422940();
        draw_number(commercial_managers[DAT_006e8b04].contract_length, aa + 5, 0x9c, 0);
        draw_text(&DAT_00715eac, draw_number(commercial_managers[DAT_006e8b04].commission, kk + 5, 0xb5, 0) + 2, 0xb5, 0);
        draw_money(&DAT_00715eb0, commercial_managers[DAT_006e8b04].salary, dd + 5,
            0x9c, 0);
        draw_number((int)commercial_managers[DAT_006e8b04].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)commercial_managers[DAT_006e8b04].ability], rr + 5, 0x83, 0
            );
        draw_text(&commercial_manager_names + (char)commercial_managers[DAT_006e8b04].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[commercial_managers[DAT_006e8b04].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1960, &text_buffer, 0xff);
        ii.slot46 = &text_buffer;
        draw_text(ii.slot46, uu + 5, 0x68, 0);
        draw_number((int)commercial_managers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)commercial_managers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        ll = &commercial_manager_names + (char)commercial_managers[page_choice_1].id * 0x14;
        draw_text(ll, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff2, &text_buffer, 0xff);
            ii.slot47 = &text_buffer;
            sprintf(qq, ii.slot47,
                &team_names +
                (unsigned int)teams[(char)commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)commercial_managers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x195f, &text_buffer, 0xff);
            ii.slot48 = &text_buffer;
            sprintf(qq, ii.slot48, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x195f, &text_buffer, 0xff);
            ii.slot49 = &text_buffer;
            sprintf(qq, ii.slot49,
                &team_names +
                (unsigned int)teams[(char)commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1962, &text_buffer, 0xff);
        ii.slot50 = &text_buffer;
        sprintf(qq, ii.slot50, (int)current_year);
        draw_text(qq, nn, 0x51, 6);
        LoadStringA(app_instance, 0x1962, &text_buffer, 0xff);
        ii.slot51 = &text_buffer;
        sprintf(qq, ii.slot51, current_year + 1);
        draw_text(qq, xx, 0x51, 6);
        draw_money(&DAT_00715eb4, commercial_managers[page_choice_1].salary,
            dd + gg + 5, 0x9c, 0);
        draw_number(commercial_managers[page_choice_1].contract_length, aa + gg + 5, 0x9c, 0
            );
        draw_text(&DAT_00715eb8, draw_number(commercial_managers[page_choice_1].commission, kk + gg + 5, 0xb5, 0) + 2, 0xb5, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[commercial_managers[page_choice_1].morale],
            hh + gg + 5, 0x83, 0);
        restore_area(0x1cc, 0x14a, 0x96, 0x16);
        restore_area(0x1f0, 0x137, 0x24, 0x16);
        text_colour = 100;
        LoadStringA(app_instance, 0x1964, &text_buffer, 0xff);
        ii.slot52 = &text_buffer;
        draw_text(ii.slot52, 499, 0x138, 0);
        LoadStringA(app_instance, 0x1965, &text_buffer, 0xff);
        ii.slot53 = &text_buffer;
        draw_text(ii.slot53, 499, 0x149, 0);
        if (teams[player_team].staff_talks[3][page_choice_1] == 3) {
            pp = 1;
        }
        break;
    }
    if (pp == 1) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x1966, &text_buffer, 0xff);
        ii.slot54 = &text_buffer;
        draw_text(ii.slot54, 0x41, 0xf4, 0);
        LoadStringA(app_instance, 0x1967, &text_buffer, 0xff);
        ii.slot55 = &text_buffer;
        draw_text(ii.slot55, 0x41, 0x103, 0);
        disable_control(control_count - 1);
        control_count = DAT_006ba6e4 - 5;
    }
    else {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1969, &text_buffer, 0xff);
        ii.slot56 = &text_buffer;
        ww = draw_text(ii.slot56, 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(ll, ww + 4, 0xf4, 0);
    }
}
