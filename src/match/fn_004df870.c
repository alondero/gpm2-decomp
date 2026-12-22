// MATCH: exact
// Oracle function at virtual address 0x004df870.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"
#include "chassis.h"

extern int page_choice_1;
extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern int DAT_0069cf08;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
extern char DAT_006f7390;
extern char part_count;
extern short current_year;
extern char DAT_0071a910;
extern char DAT_0071a914;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern unsigned char *component_names;
extern char s__s__s_0071a908[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int upper_case(unsigned char *param_1);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned char * newest_part(int param_1, int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void draw_rules_page(void)
{
    char *ss;
    char *cc;
    char *vv;
    char *ff;
    char *ii;
    char *bbb;
    char *ll;
    char *eee;
    char *hhh;
    char *oo;
    char *kkk;
    char *rr;
    char *bb;
    char *uu;
    char *ee;
    char *xx;
    char *hh;
    char *aaa;
    char *kk;
    char *ddd;
    char *ggg;
    char *nn;
    int jjj;
    char qq[92];
    UINT aa;
    int tt;
    int dd;
    int ww;
    unsigned int gg;
    unsigned int jj;
    char ccc[92];
    unsigned int mm;
    unsigned int fff;
    unsigned int iii;
    unsigned int pp;

    jjj = 0;
    jj = 0x43;
    pp = 0x5a;
    iii = 0x118;
    fff = 0x19a;
    if (page_choice_1 == 3) {
        draw_page_background(0x6a);
    }
    else {
        draw_page_background(0x30);
    }
    text_colour = 0xb;
    if (page_choice_1 == 3) {
        LoadStringA(app_instance, (unsigned int)teams[0].scenario, &title_buffer, 0xff);
        nn = &title_buffer;
        strcpy(qq, nn);
        upper_case(qq);
        LoadStringA(app_instance, 0x3b82, &text_buffer, 0xff);
        ggg = &text_buffer;
        sprintf(ccc, s__s__s_0071a908, ggg, qq);
    }
    else {
        LoadStringA(app_instance, 0x104a, &text_buffer, 0xff);
        ddd = &text_buffer;
        sprintf(ccc, ddd, (int)current_year);
    }
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    kk = &text_buffer;
    FUN_004e4810(kk, ccc, 0x2d, 0x38);
    if (page_choice_1 != 3) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x104b, &text_buffer, 0xff);
        aaa = &text_buffer;
        draw_text(aaa, pp, 0x4f, 0);
        LoadStringA(app_instance, 0x104c, &text_buffer, 0xff);
        hh = &text_buffer;
        draw_text(hh, iii, 0x4f, 0);
    }
    if (page_choice_1 == 0) {
        tt = 0x5f;
        for (jjj = 0; jjj <= 7; jjj = jjj + 1) {
            if (((jjj != 0x10) && (jjj != 0x12)) && (jjj != 10)) {
                dd = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text((&component_names)[jjj], pp, tt, 0);
                if ((*(char *)((int)&newest_legal_part + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(app_instance, 0x104d, &text_buffer, 0xff);
                    xx = &text_buffer;
                    draw_text(xx, iii, tt, 0);
                }
                else if ((unsigned char)(&part_count)[jjj] - 1 ==
                    (int)*(char *)((int)&newest_legal_part + jjj)) {
                    LoadStringA(app_instance, 0x104e, &text_buffer, 0xff);
                    ee = &text_buffer;
                    draw_text(ee, iii, tt, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a910,
                        part_name(0, 0, jjj, (int)*(char *)((int)&newest_legal_part + jjj), &aa));
                    draw_text(ccc, iii, tt, 0);
                }
                text_colour = 0xdc;
                if (((DAT_0069cf08 | 0) & dd) != 0) {
                    LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                    uu = &text_buffer;
                    draw_text(uu, fff, tt, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &ww);
                if ((unsigned char)(&part_count)[jjj] - 1 == ww) {
                    ww = newest_part((int)player_team, jjj);
                }
                if (*(char *)((int)&newest_legal_part + jjj) < ww) {
                    draw_picture(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                else {
                    draw_picture(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                tt = tt + 0x10;
            }
        }
    }
    else if (page_choice_1 == 2) {
        LoadStringA(app_instance, 0x1050, &text_buffer, 0xff);
        bb = &text_buffer;
        draw_text(bb, pp, 0x5f, 0);
        LoadStringA(app_instance, 0x1051, &text_buffer, 0xff);
        rr = &text_buffer;
        sprintf(ccc, rr, (int)DAT_0069ced0 / 10, (int)DAT_0069ced0 % 10,
            (int)DAT_0069ced2 / 10, (int)DAT_0069ced2 % 10);
        draw_text(ccc, iii, 0x5f, 0);
        LoadStringA(app_instance, 0x1052, &text_buffer, 0xff);
        kkk = &text_buffer;
        draw_text(kkk, pp, 0x6e, 0);
        LoadStringA(app_instance, 0x1053, &text_buffer, 0xff);
        oo = &text_buffer;
        sprintf(ccc, oo, (int)minimum_weight);
        draw_text(ccc, iii, 0x6e, 0);
        text_colour = 0xdc;
        if ((DAT_0069cf08 & 0x10000000) != 0) {
            LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
            hhh = &text_buffer;
            draw_text(hhh, fff, 0x6f, 0);
        }
        if ((DAT_0069cf08 & 0x20000000) != 0) {
            LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
            eee = &text_buffer;
            draw_text(eee, fff, 0x5f, 0);
        }
        if (((chassis[player_team][0].weight < minimum_weight) ||
            (chassis[player_team][1].weight < minimum_weight)) ||
            (chassis[player_team][2].weight < minimum_weight)) {
            draw_picture(2, jj, 0x6d, 0x14, 0x14, &DAT_006f7390);
        }
        else {
            draw_picture(3, jj, 0x6d, 0x14, 0x14, &DAT_006f7390);
        }
        draw_picture(3, jj, 0x5d, 0x14, 0x14, &DAT_006f7390);
        tt = 0x7f;
        for (jjj = 0; jjj < 9; jjj = jjj + 1) {
            text_colour = 0xb;
            mm = (unsigned int)banned_driver_aids & (1 << jjj);
            gg = (unsigned int)((DAT_0069cf08 & 1 << jjj) != 0);
            draw_text((&PTR_s_Active_Suspension_0071e6f8)[jjj], pp, tt, 0);
            if (mm != 0) {
                LoadStringA(app_instance, 0x1054, &text_buffer, 0xff);
                ll = &text_buffer;
                draw_text(ll, iii, tt, 0);
            }
            else {
                LoadStringA(app_instance, 0x1055, &text_buffer, 0xff);
                bbb = &text_buffer;
                draw_text(bbb, iii, tt, 0);
            }
            text_colour = 0xdc;
            if (gg != 0) {
                LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                ii = &text_buffer;
                draw_text(ii, fff, tt, 0);
            }
            if (((1 << jjj & (unsigned int)chassis[player_team][0].driver_aids)
                != 0) && (mm != 0)) {
                draw_picture(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
            }
            else {
                draw_picture(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
            }
            tt = tt + 0x10;
        }
    }
    else if (page_choice_1 == 1) {
        tt = 0x5f;
        for (jjj = 0xb; jjj < 0x13; jjj = jjj + 1) {
            if ((jjj != 0x12) && (jjj != 0x10)) {
                dd = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text((&component_names)[jjj], pp, tt, 0);
                if ((*(char *)((int)&newest_legal_part + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(app_instance, 0x1054, &text_buffer, 0xff);
                    ff = &text_buffer;
                    draw_text(ff, iii, tt, 0);
                }
                else if ((unsigned char)(&part_count)[jjj] - 1 ==
                    (int)*(char *)((int)&newest_legal_part + jjj)) {
                    LoadStringA(app_instance, 0x1056, &text_buffer, 0xff);
                    vv = &text_buffer;
                    draw_text(vv, iii, tt, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a914,
                        part_name(0, 0, jjj, (int)*(char *)((int)&newest_legal_part + jjj), &aa));
                    upper_case(ccc);
                    draw_text(ccc, iii, tt, 0);
                }
                text_colour = 0xdc;
                if (((DAT_0069cf08 | 0) & dd) != 0) {
                    LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                    cc = &text_buffer;
                    draw_text(cc, fff, tt, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &ww);
                if ((unsigned char)(&part_count)[jjj] - 1 == ww) {
                    ww = newest_part((int)player_team, jjj);
                }
                if (*(char *)((int)&newest_legal_part + jjj) < ww) {
                    draw_picture(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                else {
                    draw_picture(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                tt = tt + 0x10;
            }
        }
    }
    else if (page_choice_1 == 3) {
        tt = 0x5f;
        aa = (teams[0].scenario - 1) * 7 + 7;
        text_colour = 0xdc;
        for (jjj = 0; jjj < 7; jjj = jjj + 1) {
            LoadStringA(app_instance, aa, &text_buffer, 0xff);
            ss = &text_buffer;
            draw_text(ss, 0x3c, tt, 0);
            aa = aa + 1;
            tt = tt + 0x10;
        }
    }
}
