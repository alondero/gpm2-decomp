// MATCH: exact
// Oracle function at virtual address 0x00454f30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#undef strlen
#undef strrchr
#include "control.h"
#include "team.h"

extern int unused_0;
extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f80;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_0069f16c;
extern char DAT_006b47ae;
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern unsigned char DAT_00715f80;
extern char DAT_00717808;
extern char DAT_0071780c;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);
void FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
int FUN_0045b510(int param_1, int param_2, int param_3);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
int draw_bar(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int newest_part(int param_1, int param_2);
int sprintf();
int strcpy();
size_t strlen();
int strrchr();

void FUN_00454f30(int param_1)
{
    struct {
        char *pc;
        int scan;
        int yrow;
        int first;
        int second;
        int signwidth;
        int savedcolor;
        int zero;
        int offer;
        int row;
        int otherrank;
        int scan2;
        int halfwidth;
        int rank;
        char sign;
        char signnul;
        unsigned char pad_sign[2];
        char text [40];
        int unused15;
    } f;

    f.sign = 0;
    f.signnul = 0;
    f.unused15 = 0xf;
    if (param_1 < 0xb) {
        f.row = param_1 + 5;
        text_colour = 0xb;
    }
    else {
        f.row = param_1 - 6;
        text_colour = 0xb;
    }
    if (((param_1 == 9) || (param_1 == 8)) || (param_1 == 0x10)) {
    }
    else {
        if (param_1 == 10) {
            text_colour = 0xb;
            f.row = f.row - 2;
        }
        strcpy(f.text, (&PTR_s_Electrical_System_0071d330)[param_1]);
        draw_text(f.text,
            (page_controls[f.row].left + 0x1e) - (text_width((int)f.text, 0) >> 1),
            page_controls[f.row].top - 0xe, 0);
        if (DAT_00645d02 != 6) {
            f.otherrank = fitted_part(page_choice_1, page_choice_2, param_1, 0, 2);
            sprintf(f.text, &DAT_00717808, part_name(page_choice_1, page_choice_2, param_1, f.otherrank, (unsigned int *)&f.rank));
        }
        else {
            f.offer = newest_part(page_choice_1, param_1);
            sprintf(f.text, &DAT_0071780c, part_name(0, 0, param_1, f.offer, (unsigned int *)&f.rank));
        }
        if ((0xc < strlen(f.text)) && (strrchr(f.text, 0x20) != (char *)0x0)) {
            f.pc = strrchr(f.text, 0x20);
            *f.pc = 0;
        }
        f.halfwidth = text_width((int)f.text, 0) >> 1;
        if (((DAT_00645d02 == 0) || (DAT_00645d02 == 6)) &&
            ((player_team != page_choice_1 && (param_1 != 10)))) {
            f.savedcolor = (int)text_colour;
            f.zero = 0;
            f.yrow = page_controls[f.row].bottom;
            if (DAT_00645d02 == 6) {
                f.rank = newest_part((int)player_team, param_1);
                f.otherrank = newest_part(page_choice_1, param_1);
            }
            else {
                part_name((int)player_team, page_choice_2, param_1, 0, (unsigned int *)&f.rank);
                for (f.scan = 0; (int)f.scan < (int)(unsigned int)(unsigned char)(&DAT_00715f80)[param_1]; f.scan = f.scan + 1) {
                    if (teams[(int)player_team].part_owned[param_1][(unsigned int)f.scan] == f.rank) break;
                }
                f.rank = f.scan;
                part_name(page_choice_1, page_choice_2, param_1, 0, (unsigned int *)&f.otherrank);
                for (f.scan = 0; (int)f.scan < (int)(unsigned int)(unsigned char)(&DAT_00715f80)[param_1]; f.scan = f.scan + 1) {
                    if (teams[page_choice_1].part_owned[param_1][(unsigned int)f.scan] == f.otherrank) break;
                }
                f.otherrank = f.scan;
            }
            f.first = FUN_0045b510((int)player_team, param_1, f.rank);
            f.second = FUN_0045b510(page_choice_1, param_1, f.otherrank);
            if (f.first == (f.second + 0)) {
                f.sign = 0x3d;
            }
            else if (f.first < (f.second + 0)) {
                f.sign = 0x2b;
            }
            else if ((f.second + 0) < f.first) {
                f.sign = 0x2d;
            }
            f.signwidth = text_width((int)&f.sign, f.zero);
            text_colour = 10;
            draw_text(&f.sign,
                ((page_controls[f.row].left + 0x1e) - (f.signwidth + f.halfwidth + 2)) + 1,
                f.yrow, f.zero);
            draw_text(&f.sign, page_controls[f.row].left + f.halfwidth + 0x21, f.yrow, f.zero);
            text_colour = 0xdc;
            draw_text(&f.sign,
                (page_controls[f.row].left + 0x1e) - (f.signwidth + f.halfwidth + 2),
                f.yrow - 1, f.zero);
            draw_text(&f.sign, page_controls[f.row].left + f.halfwidth + 0x20, f.yrow - 1, f.zero);
            text_colour = (char)f.savedcolor;
        }
        draw_text(f.text, (page_controls[f.row].left + 0x1e) - f.halfwidth,
            page_controls[f.row].bottom - 1, 0);
        if ((param_1 != 10) && (DAT_00645d02 != 6)) {
            draw_bar(page_controls[f.row].left - 6,
                page_controls[f.row].bottom + 0xe, 0x44, 8,
                (int)((short (*)[3][0x48])&DAT_006b47ae)[page_choice_1][page_choice_2][param_1], 100, 4);
            part_name(page_choice_1, page_choice_2, param_1, 0, (unsigned int *)&f.rank);
            for (f.scan2 = 0; (int)f.scan2 < 0x10; f.scan2 = f.scan2 + 1) {
                if (((unsigned char (*)[0x10])(&DAT_0069f16c + page_choice_1 * 0xe78 + f.scan2))[param_1][0] == f.rank) break;
            }
            f.rank = f.scan2;
            f.rank = FUN_0045b510(page_choice_1, param_1, f.rank) / 10;
            f.rank = (f.rank < 9 ? f.rank : 9) > 0 ? (f.rank < 9 ? f.rank : 9) : 0;
            FUN_004097f0(f.rank, page_controls[f.row].left - 7,
                page_controls[f.row].top, 5, 0x2c, page_button_pictures + 0xe2e0);
        }
    }
}
