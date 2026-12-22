// MATCH: exact
// Oracle function at virtual address 0x00416180.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0();
unsigned char * FUN_004087b0(int param_1);
unsigned int FUN_0042af30(unsigned int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00416180(void)
{
    struct frame {
        char *string5;
        char *string4;
        char *string3;
        char *string2;
        char *string1;
        int inner;
        unsigned int team;
        int outer;
        int index;
        int coords [3];
    } f;

    f.outer = 0;
    f.team = 0;
    f.coords[0] = 0xb4;
    f.coords[1] = 0x140;
    f.coords[2] = 0x1cc;
    FUN_0044ad40(4, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x2203, &DAT_006dace0, 0xff);
    f.string1 = &DAT_006dace0;
    FUN_00406de0(f.string1, 0x14, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x134, &DAT_006dace0, 0xff);
    f.string2 = &DAT_006dace0;
    FUN_00406de0(f.string2, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x135, &DAT_006dace0, 0xff);
    f.string3 = &DAT_006dace0;
    FUN_00406de0(f.string3, 0x140, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
    f.string4 = &DAT_006dace0;
    FUN_00406de0(f.string4, 0x1cc, 0x24, 0, 0xdc);
    goto outer_test;
outer_increment:
    f.outer++;
outer_test:
    if (((int)DAT_00715088 - 4 + 0) > f.outer) {
        f.team = *(unsigned int *)(&DAT_006e574c + (f.outer + 4) * 0x40);
        if (DAT_006b7588 == f.team) {
            DAT_006dd4f8 = 'd';
        }
        else {
            DAT_006dd4f8 = -0x24;
        }
        FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.team * 0xe78] * 0x14, 0x14,
            (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744, 0, (int)DAT_006dd4f8);
        for (f.inner = 0; f.inner < 3; f.inner++) {
            if ((DAT_006b7575 == f.inner) && (DAT_006b7588 == f.team)) {
                DAT_006dd4f8 = -0x24;
            }
            else {
                DAT_006dd4f8 = '';
            }
            f.index = FUN_004417d0(f.team, f.inner) - 1;
            if (0 <= f.index) {
                if (FUN_0042af30(f.index) != 0) {
                    DAT_006dd4f8 = -0x20;
                }
            }
            if (0 <= f.index) {
                FUN_00406de0(FUN_004087b0(f.index), f.coords[f.inner],
                    (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744, 0,
                    (int)DAT_006dd4f8);
            }
            else {
                LoadStringA(DAT_006f7348, 0x125c, &DAT_006dace0, 0xff);
                f.string5 = &DAT_006dace0;
                FUN_00406de0(f.string5, f.coords[f.inner],
                    (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744, 0, (int)DAT_006dd4f8);
            }
        }
        goto outer_increment;
    }
}
