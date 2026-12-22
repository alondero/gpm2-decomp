// MATCH: exact
// Oracle function at virtual address 0x004ec540.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_005b0ae0;
extern int DAT_005b0b04;
extern unsigned char DAT_005b0b10;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char text_buffer;
extern int graphics_buffer;
extern int app_instance;
extern short current_year;
extern int active_control;
extern unsigned char DAT_0071b180;
extern unsigned char DAT_0071b184;
extern unsigned char DAT_0071b188;
unsigned char * FUN_00408860(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810();
int FUN_00412760(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_004ec540(void)
{
    int dd;
    int tt;
    int gg;
    int ww;
    int jj;
    char mm[52];
    int pp;

    jj = DAT_005b0b04;
    gg = (int)(unsigned char)DAT_005b0ae0;
    pp = 0;
    FUN_00412760();
    while (jj < 0x168 && (DAT_0069c994 + 0) > gg) {
        sprintf(mm, &DAT_0071b180, *(unsigned char *)(*(int *)(&DAT_005b0b10 + gg * 4) + 0x38) + 1);
        FUN_0040d810(mm, 0x34, jj + 5, 10, 0, 0);
        FUN_0040d810(mm, 0x32, jj + 3, 0xdc, 0, 0);
        if ((*(unsigned char *)(*(int *)(&DAT_005b0b10 + gg * 4) + 1) < 0xd) &&
            ((&DAT_0069eb3b)[(unsigned int)*(unsigned char *)(*(int *)(&DAT_005b0b10 + gg * 4) + 1) * 0xe78] !=
            2)) {
            draw_picture((&DAT_0069eb33)
                [(unsigned int)*(unsigned char *)(*(int *)(&DAT_005b0b10 + gg * 4) + 1) * 0xe78], 100,
                jj, 0x80, 0x1e, graphics_buffer);
        }
        jj = jj + 3;
        FUN_0040d810(FUN_00408860((int)**(signed char **)(&DAT_005b0b10 + gg * 4)), 0xf2, jj + 2, 10, 0, 0);
        if ((&DAT_0069eb3b)[(unsigned int)*(unsigned char *)(*(int *)(&DAT_005b0b10 + gg * 4) + 1) * 0xe78] ==
            1) {
            FUN_0040d810(FUN_00408860((int)**(signed char **)(&DAT_005b0b10 + gg * 4)), 0xf0, jj, 0xe0, 0, 0);
        }
        else {
            FUN_0040d810(FUN_00408860((int)**(signed char **)(&DAT_005b0b10 + gg * 4)), 0xf0, jj, 0xdc, 0, 0);
        }
        sprintf(mm, &DAT_0071b184, (unsigned int)*(unsigned short *)(*(int *)(&DAT_005b0b10 + gg * 4) + 0x3a));
        FUN_0040d810(mm, 0x21e, jj + 2, 10, 0, 0);
        FUN_0040d810(mm, 0x21c, jj, 0xdc, 0, 0);
        jj = jj + 0x20;
        gg = gg + 1;
    }
LAB_004ec7bd:
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x28) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        DAT_005b0ae0++;
        if ((int)(unsigned char)DAT_005b0ae0 == DAT_0069c994) {
            DAT_005b0b04 = 0x168;
            DAT_005b0ae0 = 0;
        }
    }
    restore_area(0x32, 0x28, 0x244, 0x1e);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((FUN_0044fce0() == 1) && (active_control == 1)) {
        FUN_0044eb90(1, 0x40);
    }
    else {
        FUN_0044eb90(1, 0);
    }
    LoadStringA(app_instance, 0x22fc, &text_buffer, 0xff);
    tt = (int)&text_buffer;
    FUN_0040d810(tt, 0x16, 0x1b, 10, 0, 0);
    LoadStringA(app_instance, 0x22fc, &text_buffer, 0xff);
    dd = (int)&text_buffer;
    ww = FUN_0040d810(dd, 0x13, 0x18, 0xdc, 0, 0);
    sprintf(mm, &DAT_0071b188, (int)current_year);
    FUN_0040d810(mm, ww + 9, 0x1b, 10, 0, 0);
    FUN_0040d810(mm, ww + 6, 0x18, 0xe0, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
