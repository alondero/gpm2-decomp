// MATCH: exact
// Oracle function at virtual address 0x0046dd90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "team.h"

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
unsigned int FUN_0045c000(int param_1, int param_2);
int FUN_0046daa0(int param_1, int param_2);
unsigned int FUN_0046db80(int param_1, int param_2, unsigned int param_3);
int FUN_0046ec20(void);
unsigned char * FUN_004a6370(unsigned int param_1);
unsigned int FUN_004ce400(unsigned int param_1, unsigned int param_2, int param_3);
int sprintf();

void FUN_0046dd90(int param_1, int param_2, int param_3, int param_4)
{
    struct frame {
        int cached_title;
        int cached_format;
        int local_dc;
        int local_d8;
        int local_d4;
        int iVar1;
        char local_cc [200];
    } f;

    f.local_d8 = 0;
    f.local_d4 = 0;
    for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
        if ((FUN_004ce400(param_1, param_2, f.local_dc) != 0) &&
            (chassis[param_1][param_2].condition[f.local_dc] != 100)) {
            f.iVar1 = fitted_part(param_1, param_2, f.local_dc, 0, 2);
            f.local_d8 = f.local_d8 + *(int *)(&DAT_006b2250 + (f.local_dc * 0x10 + f.iVar1) * 6);
            f.local_d4 = f.local_d4 + 10;
        }
    }
    if (FUN_0046db80(param_1, f.local_d4, f.local_d8) != 0) {
        LoadStringA(app_instance, 0x26fc, &text_buffer, 0xff);
        f.cached_format = (int)&text_buffer;
        sprintf(f.local_cc, (char *)f.cached_format, FUN_004a6370(f.local_d8));
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        f.cached_title = (int)&title_buffer;
        if (FUN_0044d760(main_window, f.local_cc, (char *)f.cached_title, 1) == 1) {
            for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
                if ((FUN_004ce400(param_1, param_2, f.local_dc) != 0) &&
                    (chassis[param_1][param_2].condition[f.local_dc] != 100)) {
                    f.iVar1 = fitted_part(param_1, param_2, f.local_dc, 0, 2);
                    if (FUN_0045bae0(param_1, param_2, f.local_dc, f.iVar1, 0) == 0) {
                        if (FUN_0045c000(param_1, (int)(unsigned char)(&DAT_0069f16c + (param_1 * 0x39e * 4 + (&f.iVar1)[0]))[f.local_dc * 0x10]) != 0) {
                            FUN_0045bae0(param_1, param_2, f.local_dc, (int)(unsigned char)((char *)&teams[param_1].part_owned[0][(int)(char)(&DAT_0069ced4)[f.local_dc]])[f.local_dc * 0x10], 0);
                        }
                    }
                }
            }
            FUN_0046daa0(param_1, param_2);
            FUN_00406e20(4);
            FUN_0046ec20();
        }
    }
}
