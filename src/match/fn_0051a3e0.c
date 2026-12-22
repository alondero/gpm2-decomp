// MATCH: exact
// Oracle function at virtual address 0x0051a3e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_00638ba8;
extern short DAT_00645d02;
extern char DAT_00647460;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern char DAT_0067db2b;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern short DAT_006b1ca0;
extern short DAT_006b1fac;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c238;
extern char s___2d__0071c230[];
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
unsigned char * FUN_004087b0(int param_1);
int FUN_00521d40(unsigned int param_1, char *param_2);
int sprintf();
int strcpy();

void FUN_0051a3e0(void)
{
    struct {
        int final_string;
        int row_offset;
        int valid;
        int heading8;
        int heading7;
        int heading6;
        int heading5;
        int heading4;
        int heading3;
        int heading2;
        int heading1;
        int alt_title;
        int title;
        int inner;
        int driver;
        int row;
        int time_swap;
        int order[39];
        int count;
        int y;
        int times[39];
        int x;
        int swap;
        char text[152];
        int zero;
        int positions[39];
    } f;

    f.row = 0;
    f.zero = 0;
    f.count = 0;
    if (DAT_00645d02 == 10) {
        LoadStringA(DAT_006f7348, 0x23ae, &DAT_006dace0, 0xff);
        f.title = (int)&DAT_006dace0;
        strcpy(f.text, f.title);
    }
    else {
        LoadStringA(DAT_006f7348, 0x2323, &DAT_006dace0, 0xff);
        f.alt_title = (int)&DAT_006dace0;
        strcpy(f.text, f.alt_title);
    }
    DAT_006dd4f8 = 10;
    FUN_00403d00(f.text, 0x140, 0x3f, 9);
    DAT_006dd4f8 = 0xe0;
    FUN_00403d00(f.text, 0x140, 0x3d, 9);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    f.heading1 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading1, 7, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    f.heading2 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading2, 0x145, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    f.heading3 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading3, 0x8e, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    f.heading4 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading4, 0x1cc, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    f.heading5 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading5, 0xe4, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    f.heading6 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading6, 0x223, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    f.heading7 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading7, 0x125, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
    f.heading8 = (int)&DAT_006dace0;
    FUN_004039a0(f.heading8, 0x263, 0x88, 0);
    for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
        f.order[f.row] = f.row;
        if ((*(unsigned char *)(f.row * 0x606 + 0x514 + DAT_00638ba8) == 5) ||
            (*(unsigned char *)(f.row * 0x606 + 0x514 + DAT_00638ba8) == 25)) {
            f.valid = 1;
        }
        else {
            f.valid = 0;
        }
        if (f.valid == 0) {
            f.times[f.row] = -3;
            f.positions[f.row] = -3;
        }
        else {
            f.count = f.count + 1;
            f.times[f.row] =
                (*(short *)(&DAT_0065125a + f.row * 0xe) * 100 | 0) +
                *(short *)(&DAT_00651256 + f.row * 0xe) * 360000 +
                *(short *)(&DAT_00651258 + f.row * 0xe) * 6000 +
                (int)*(short *)(&DAT_0065125c + f.row * 0xe) / 100;
            f.positions[f.row] = (int)*(short *)(&DAT_00651254 + f.row * 0xe);
        }
    }
    for (f.row = 0; f.row < 0x26; f.row = f.row + 1) {
        f.inner = 0;
        goto inner_test;
    inner_increment:
        f.inner = f.inner + 1;
    inner_test:
        if (f.inner < 0x26) {
            if (f.positions[f.inner] < f.positions[f.inner + 1]) {
                f.time_swap = f.times[f.inner + 1];
                f.times[f.inner + 1] = f.times[f.inner];
                f.times[f.inner] = f.time_swap;
                f.swap = f.positions[f.inner + 1];
                f.positions[f.inner + 1] = f.positions[f.inner];
                f.positions[f.inner] = f.swap;
                f.swap = f.order[f.inner + 1];
                f.order[f.inner + 1] = f.order[f.inner];
                f.order[f.inner] = f.swap;
                goto inner_increment;
            }
            if ((f.positions[f.inner + 1] == f.positions[f.inner]) &&
                (f.times[f.inner + 1] < f.times[f.inner])) {
                f.time_swap = f.times[f.inner + 1];
                f.times[f.inner + 1] = f.times[f.inner];
                f.times[f.inner] = f.time_swap;
                f.swap = f.positions[f.inner + 1];
                f.positions[f.inner + 1] = f.positions[f.inner];
                f.positions[f.inner] = f.swap;
                f.swap = f.order[f.inner + 1];
                f.order[f.inner + 1] = f.order[f.inner];
                f.order[f.inner] = f.swap;
                goto inner_increment;
            }
        inner_bottom:
            goto inner_increment;
        }
    }
    if (DAT_0067db2b == 0) {
        for (f.row = 0; (DAT_006b1fac | 0) > f.row; f.row = f.row + 1) {
            f.order[f.row] = (int)(short)(&DAT_006b1ca0)[f.row * 0xd];
        }
    }
    for (f.row = 0; f.row < f.count; f.row = f.row + 1) {
        if (f.row >= 0xd) {
            f.x = 0x145;
        }
        else {
            f.x = 7;
        }
        if (f.row >= 0xd) {
            f.row_offset = (f.row - 0xd) << 4;
        }
        else {
            f.row_offset = f.row << 4;
        }
        f.y = f.row_offset + 0x98;
        f.driver = f.order[f.row];
        DAT_006dd4f8 = 0xb;
        if (*(short *)(f.driver * 0x606 + 6 + DAT_00638ba8) == 0x82) {
            DAT_006dd4f8 = 100;
        }
        if ((unsigned char)(&DAT_0069eb3b)[*(short *)(f.driver * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
            DAT_006dd4f8 = 0xdc;
        }
        sprintf(f.text, s___2d__0071c230, f.row + 1);
        FUN_004039a0(f.text, f.x, f.y, 0);
        FUN_004039a0(FUN_004087b0((int)*(short *)(&DAT_00651250 + f.driver * 0xe)), f.x + 0x16, f.y, 0);
        FUN_004039a0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[*(short *)(&DAT_00651252 + f.driver * 0xe) * 0xe78] * 0x14
            , f.x + 0x87, f.y, 0);
        if (*(short *)(f.driver * 0x606 + 6 + DAT_00638ba8) == 0x82) {
            FUN_00521d40((int)(char)(&DAT_00647460)[f.driver], f.text);
        }
        else {
            LoadStringA(DAT_006f7348, 0x2333, &DAT_006dace0, 0xff);
            f.final_string = (int)&DAT_006dace0;
            sprintf(f.text, f.final_string);
        }
        FUN_004039a0(f.text, f.x + 0xdf, f.y, 0);
        sprintf(f.text, &DAT_0071c238, (unsigned int)*(unsigned char *)(f.driver * 0x606 + 0x21 + DAT_00638ba8));
        FUN_004039a0(f.text, f.x + 0x12e - FUN_00407d40(f.text, 0), f.y, 0);
    }
}
