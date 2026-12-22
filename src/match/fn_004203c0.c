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
extern int offer_control_count;
extern char text_buffer;
extern char team_logo;
extern short player_team;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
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
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_sponsorship_share_label(void);
int draw_sponsorship_share_label_2(void);
int draw_negotiation_strip(void);
int disable_control(int control);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_staff_offer_page(void)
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
    unsigned char *text_4;
    int team_k;
    unsigned char pictures [1024];
    int uu;
    int hh;
    unsigned int x;
    int kk;
    unsigned int the_x;
    int aa;
    char text_m [160];
    int dd;
    int tt;
    int gg;
    int x_3;
    int jj;
    unsigned int x_2;
    char pp;

    pp = 0;
    x = 0x153;
    the_x = 0x24;
    gg = x - the_x;
    x_3 = 0;
    x_2 = 0x1d0;
    draw_page_background(7);
    draw_negotiation_strip();
    text_colour = 0xb;
    bb = 0;
    switch(staff_kind) {
    case 4:
        team_k = (int)(char)designers[page_choice_1].team;
        break;
    case 5:
        team_k = (int)(char)engineers[page_choice_1].team;
        break;
    case 6:
        team_k = (int)(char)mechanics[page_choice_1].team;
        break;
    case 7:
        team_k = (int)(char)commercial_managers[page_choice_1].team;
        break;
    }
    if ((team_k < 0xd) && (teams[team_k].control != 2)) {
        load_file_block(s_compicon_edy_00715e54, pictures, 0x400,
            teams[team_k].logo
            );
        bb = 1;
    }
    if (bb) {
        draw_picture(0, 0x23a, 0x3c, 0x20, 0x20, pictures);
    }
    draw_picture(0, 0x104, 0x3c, 0x20, 0x20, &team_logo);
    LoadStringA(app_instance, 0x26aa, &text_buffer, 0xff);
    ii.slot0 = &text_buffer;
    draw_panel_text(ii.slot0, x_2, 0xf4, 0, 0xb);
    LoadStringA(app_instance, 0x26ac, &text_buffer, 0xff);
    ii.slot1 = &text_buffer;
    draw_panel_text(ii.slot1, x_2, 0x105, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot2 = &text_buffer;
    draw_panel_text(ii.slot2, x_2, 0x11f, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot3 = &text_buffer;
    jj = draw_panel_text(ii.slot3, x_2, 0x138, 0, 0xc1);
    if (staff_kind != 7) {
        LoadStringA(app_instance, 0x26a7, &text_buffer, 0xff);
        ii.slot4 = &text_buffer;
        draw_panel_text(ii.slot4, jj + 2, 0x138, 0, 100);
        LoadStringA(app_instance, 0x26a8, &text_buffer, 0xff);
        ii.slot5 = &text_buffer;
        draw_panel_text(ii.slot5, x_2, 0x14e, 0, 100);
    }
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    ii.slot6 = &text_buffer;
    draw_panel_text(ii.slot6, x, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x268b, &text_buffer, 0xff);
    ii.slot7 = &text_buffer;
    uu = draw_panel_text(ii.slot7, x, 0x68, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    ii.slot8 = &text_buffer;
    jj = draw_panel_text(ii.slot8, x, 0x75, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    ii.slot9 = &text_buffer;
    tt = draw_panel_text(ii.slot9, x, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x26ab, &text_buffer, 0xff);
    ii.slot10 = &text_buffer;
    hh = draw_panel_text(ii.slot10, 0x182, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, &text_buffer, 0xff);
    ii.slot11 = &text_buffer;
    rr = draw_panel_text(ii.slot11, 0x1f0, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    ii.slot12 = &text_buffer;
    dd = draw_panel_text(ii.slot12, x, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot13 = &text_buffer;
    aa = draw_panel_text(ii.slot13, 0x1c4, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot14 = &text_buffer;
    kk = draw_panel_text(ii.slot14, x, 0xb5, 0, 0xc1);
    if (staff_kind != 7) {
        LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
        ii.slot15 = &text_buffer;
        draw_panel_text(ii.slot15, kk + 5, 0xb5, 0, 100);
        LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
        ii.slot16 = &text_buffer;
        kk = draw_panel_text(ii.slot16, kk + 5, 0xc9, 0, 100);
    }
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    ii.slot17 = &text_buffer;
    draw_panel_text(ii.slot17, the_x, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x268b, &text_buffer, 0xff);
    ii.slot18 = &text_buffer;
    uu = draw_panel_text(ii.slot18, the_x, 0x68, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    ii.slot19 = &text_buffer;
    jj = draw_panel_text(ii.slot19, the_x, 0x75, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    ii.slot20 = &text_buffer;
    tt = draw_panel_text(ii.slot20, the_x, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x26ab, &text_buffer, 0xff);
    ii.slot21 = &text_buffer;
    hh = draw_panel_text(ii.slot21, 0x54, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268e, &text_buffer, 0xff);
    ii.slot22 = &text_buffer;
    rr = draw_panel_text(ii.slot22, 0xc3, 0x83, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    ii.slot23 = &text_buffer;
    dd = draw_panel_text(ii.slot23, the_x, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2690, &text_buffer, 0xff);
    ii.slot24 = &text_buffer;
    aa = draw_panel_text(ii.slot24, 0x96, 0x9c, 0, 0xc1);
    LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
    ii.slot25 = &text_buffer;
    kk = draw_panel_text(ii.slot25, the_x, 0xb5, 0, 0xc1);
    if (staff_kind != 7) {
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
    switch(staff_kind) {
    case 4:
        draw_number(designers[page_subject].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e64, designers[page_subject].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e68, designers[page_subject].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e6c, designers[page_subject].salary, dd + 5,
            0x9c, 0);
        draw_number((int)designers[page_subject].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)designers[page_subject].ability], rr + 5, 0x83, 0
            );
        draw_text(&designer_names + (char)designers[page_subject].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[designers[page_subject].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1951, &text_buffer, 0xff);
        ii.slot28 = &text_buffer;
        draw_text(ii.slot28, uu + 5, 0x69, 0);
        draw_number((int)designers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)designers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        text_4 = &designer_names + (char)designers[page_choice_1].id * 0x14;
        draw_text(text_4, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1fef, &text_buffer, 0xff);
            ii.slot29 = &text_buffer;
            sprintf(text_m, ii.slot29,
                &team_names +
                (unsigned int)teams[(char)designers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)designers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x1950, &text_buffer, 0xff);
            ii.slot30 = &text_buffer;
            sprintf(text_m, ii.slot30, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x1950, &text_buffer, 0xff);
            ii.slot31 = &text_buffer;
            sprintf(text_m, ii.slot31,
                &team_names +
                (unsigned int)teams[(char)designers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1953, &text_buffer, 0xff);
        ii.slot32 = &text_buffer;
        sprintf(text_m, ii.slot32, (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        LoadStringA(app_instance, 0x1953, &text_buffer, 0xff);
        ii.slot33 = &text_buffer;
        sprintf(text_m, ii.slot33, current_year + 1);
        draw_text(text_m, x, 0x51, 6);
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
        draw_number(engineers[page_subject].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e7c, engineers[page_subject].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e80, engineers[page_subject].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e84, engineers[page_subject].salary, dd + 5,
            0x9c, 0);
        draw_number((int)engineers[page_subject].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)engineers[page_subject].ability], rr + 5, 0x83, 0
            );
        draw_text(&engineer_names + (char)engineers[page_subject].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[engineers[page_subject].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1956, &text_buffer, 0xff);
        ii.slot34 = &text_buffer;
        draw_text(ii.slot34, uu + 5, 0x68, 0);
        draw_number((int)engineers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)engineers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        text_4 = &engineer_names + (char)engineers[page_choice_1].id * 0x14;
        draw_text(text_4, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff0, &text_buffer, 0xff);
            ii.slot35 = &text_buffer;
            sprintf(text_m, ii.slot35,
                &team_names +
                (unsigned int)teams[(char)engineers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)engineers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x1955, &text_buffer, 0xff);
            ii.slot36 = &text_buffer;
            sprintf(text_m, ii.slot36, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x1955, &text_buffer, 0xff);
            ii.slot37 = &text_buffer;
            sprintf(text_m, ii.slot37,
                &team_names +
                (unsigned int)teams[(char)engineers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1958, &text_buffer, 0xff);
        ii.slot38 = &text_buffer;
        sprintf(text_m, ii.slot38, (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        LoadStringA(app_instance, 0x1958, &text_buffer, 0xff);
        ii.slot39 = &text_buffer;
        sprintf(text_m, ii.slot39, current_year + 1);
        draw_text(text_m, x, 0x51, 6);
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
        draw_number(mechanics[page_subject].contract_length, aa + 5, 0x9c, 0);
        draw_money(&DAT_00715e94, mechanics[page_subject].race_bonus, kk + 5,
            0xb5, 0);
        draw_money(&DAT_00715e98, mechanics[page_subject].championship_bonus, kk + 5,
            0xc9, 0);
        draw_money(&DAT_00715e9c, mechanics[page_subject].salary, dd + 5,
            0x9c, 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[mechanics[page_subject].morale],
            hh + 5, 0x83, 0);
        draw_number((int)mechanics[page_subject].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)mechanics[page_subject].ability], rr + 5, 0x83, 0
            );
        draw_text(&mechanic_names + (char)mechanics[page_subject].id * 0x14, jj + 5, 0x75
            , 0);
        LoadStringA(app_instance, 0x195b, &text_buffer, 0xff);
        ii.slot40 = &text_buffer;
        draw_text(ii.slot40, uu + 5, 0x68, 0);
        draw_number((int)mechanics[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)mechanics[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        text_4 = &mechanic_names + (char)mechanics[page_choice_1].id * 0x14;
        draw_text(text_4, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff1, &text_buffer, 0xff);
            ii.slot41 = &text_buffer;
            sprintf(text_m, ii.slot41,
                &team_names +
                (unsigned int)teams[(char)mechanics[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)mechanics[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x195a, &text_buffer, 0xff);
            ii.slot42 = &text_buffer;
            sprintf(text_m, ii.slot42, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x195a, &text_buffer, 0xff);
            ii.slot43 = &text_buffer;
            sprintf(text_m, ii.slot43,
                &team_names +
                (unsigned int)teams[(char)mechanics[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x195d, &text_buffer, 0xff);
        ii.slot44 = &text_buffer;
        sprintf(text_m, ii.slot44, (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        LoadStringA(app_instance, 0x195d, &text_buffer, 0xff);
        ii.slot45 = &text_buffer;
        sprintf(text_m, ii.slot45, current_year + 1);
        draw_text(text_m, x, 0x51, 6);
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
        draw_sponsorship_share_label();
        draw_sponsorship_share_label_2();
        draw_number(commercial_managers[page_subject].contract_length, aa + 5, 0x9c, 0);
        draw_text(&DAT_00715eac, draw_number(commercial_managers[page_subject].commission, kk + 5, 0xb5, 0) + 2, 0xb5, 0);
        draw_money(&DAT_00715eb0, commercial_managers[page_subject].salary, dd + 5,
            0x9c, 0);
        draw_number((int)commercial_managers[page_subject].age, tt + 5, 0x83, 0);
        draw_text((&PTR_s_Fair_0071cd30)[(char)commercial_managers[page_subject].ability], rr + 5, 0x83, 0
            );
        draw_text(&commercial_manager_names + (char)commercial_managers[page_subject].id * 0x14, jj + 5, 0x75
            , 0);
        draw_text((&PTR_s_Very_Low_0071cd88)[commercial_managers[page_subject].morale],
            hh + 5, 0x83, 0);
        LoadStringA(app_instance, 0x1960, &text_buffer, 0xff);
        ii.slot46 = &text_buffer;
        draw_text(ii.slot46, uu + 5, 0x68, 0);
        draw_number((int)commercial_managers[page_choice_1].age, tt * 1 + gg + 5, 0x83, 0
            );
        draw_text((&PTR_s_Fair_0071cd30)[(char)commercial_managers[page_choice_1].ability],
            rr + gg + 5, 0x83, 0);
        text_4 = &commercial_manager_names + (char)commercial_managers[page_choice_1].id * 0x14;
        draw_text(text_4, jj + gg + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            LoadStringA(app_instance, 0x1ff2, &text_buffer, 0xff);
            ii.slot47 = &text_buffer;
            sprintf(text_m, ii.slot47,
                &team_names +
                (unsigned int)teams[(char)commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[(char)commercial_managers[page_choice_1].team].control == 2) {
            LoadStringA(app_instance, 0x195f, &text_buffer, 0xff);
            ii.slot48 = &text_buffer;
            sprintf(text_m, ii.slot48, &team_names + 0x104);
        }
        else {
            LoadStringA(app_instance, 0x195f, &text_buffer, 0xff);
            ii.slot49 = &text_buffer;
            sprintf(text_m, ii.slot49,
                &team_names +
                (unsigned int)teams[(char)commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, uu + gg + 5, 0x68, 0);
        LoadStringA(app_instance, 0x1962, &text_buffer, 0xff);
        ii.slot50 = &text_buffer;
        sprintf(text_m, ii.slot50, (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        LoadStringA(app_instance, 0x1962, &text_buffer, 0xff);
        ii.slot51 = &text_buffer;
        sprintf(text_m, ii.slot51, current_year + 1);
        draw_text(text_m, x, 0x51, 6);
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
        control_count = offer_control_count - 5;
    }
    else {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1969, &text_buffer, 0xff);
        ii.slot56 = &text_buffer;
        x_3 = draw_text(ii.slot56, 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(text_4, x_3 + 4, 0xf4, 0);
    }
}
