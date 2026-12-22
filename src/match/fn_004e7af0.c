// MATCH: exact
// Oracle function at virtual address 0x004e7af0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_005bb144;
extern unsigned char DAT_005ca094;
extern char DAT_005ca184;
extern short DAT_00645d02;
extern int page_choice_1;
extern short race_index;
extern char text_colour;
extern short current_year;
extern char DAT_00716260;
extern char DAT_00716278;
extern char s_news__s_0071afa8[];
extern char s_news__s_0071afb0[];
extern char s_news__s_0071afb8[];
extern char s_news_df_d_pcx_0071af98[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int draw_number(int a1, int a2, int a3, int a4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
unsigned int helmet_number(int param_1);
char * FUN_00475400(char *param_1, unsigned int param_2, int param_3, int param_4);
int FUN_004e7f30(char *param_1, unsigned int param_2, int param_3, unsigned char param_4, int param_5, int param_6);
int sprintf();

void FUN_004e7af0(void)
{
    unsigned int gg;
    unsigned char ww [4];
    char jj [92];
    int mm;
    int pp;

    mm = page_choice_1 * 0xf0 + DAT_005bb144;
    text_colour = 10;
    if ((*(char *)(mm + 0xec) & 1) == 1) {
        draw_page_background(0x37);
        FUN_004e7f30(mm, 0xba, 0x40, 10, 10, 0x140);
        if ((*(unsigned char *)(mm + 0xec) & 2) == 2) {
            if (0x4e < *(short *)(mm + 0xe8)) {
                *(unsigned short *)(mm + 0xe8) = 0;
            }
            sprintf(jj, s_news_df_d_pcx_0071af98, helmet_number((int)*(short *)(mm + 0xe8)));
            if (load_file(jj, ww, 1) == 0) {
                sprintf(jj, s_news__s_0071afa8, mm + 200);
            }
        }
        else {
            sprintf(jj, s_news__s_0071afb0, mm + 200);
        }
        load_page_picture(jj, 0x168, 0x41, 0x100, 0x15e, 0x37);
    }
    else {
        draw_page_background(0x36);
        FUN_004e7f30(mm, 0x141, 0x10e, 10, 10, 0x24e);
        sprintf(jj, s_news__s_0071afb8, mm + 200);
        load_page_picture(jj, 0x1a, 0x40, 0x24e, 200, 0x27);
    }
    pp = (unsigned char)(&DAT_00716260)[race_index] - 3;
    gg = (unsigned int)(unsigned char)(&DAT_00716278)[race_index];
    if (pp < 0) {
        pp = pp + 0x1f;
        gg = gg - 1;
    }
    if ((DAT_00645d02 == 10) && (*(int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c) != 0)) {
        FUN_00475400(jj, pp, 0xb, (int)current_year);
    }
    else {
        FUN_00475400(jj, pp, gg, (int)current_year);
    }
    draw_number(page_choice_1 + 7, 0x262, 5, 7);
    draw_text(jj, 0x19, 0x1b6, 7);
}
