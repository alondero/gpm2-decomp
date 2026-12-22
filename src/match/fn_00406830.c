// MATCH: exact
// Oracle function at virtual address 0x00406830.

#include "control.h"

extern char DAT_006db300;
extern char DAT_006dd4f8;
extern char DAT_006dd500;
extern char DAT_006dfb10;
extern char DAT_006e575c[];
extern int DAT_006f7350;
extern int DAT_006f7374;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0046f310(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00406830(int param_1, int param_2)
{
    struct frame {
        int local_24;
        int iVar1;
        int iVar2;
        int local_10;
        int local_14;
        int local_18;
        unsigned int local_c;
        unsigned int local_8;
    } f;

    f.local_10 = panel_controls[param_1].left;
    f.iVar1 = panel_controls[param_1].top;
    f.iVar2 = panel_controls[param_1].tiles;
    f.local_18 = f.local_10;
    f.local_8 = 0;
    f.local_c = 0;
    if ((param_1 == -1) || ((DAT_006e575c[param_1 * 0x40] & 1) == 1)) return;
    if (((panel_controls[param_1].type != 4) &&
        (panel_controls[param_1].type != 9)) &&
        (panel_controls[param_1].type != 10)) {
        if ((param_2 & 0x40) != 0) {
            f.local_14 = panel_controls[param_1].field_20;
            f.local_8 = 1;
            f.local_c = 1;
        }
        else {
            f.local_14 = panel_controls[param_1].field_24;
        }
        if (((panel_controls[param_1].type == 8) ||
            (panel_controls[param_1].type == 0x10)) ||
            (panel_controls[param_1].type == 0x20)) {
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x14, 0x14, &DAT_006db300);
            if ((param_2 & 4) != 0) goto function_end;
            FUN_0044d670(panel_controls[param_1].left, panel_controls[param_1].top,
                panel_controls[param_1].field_38,
                panel_controls[param_1].bottom + 1);
            return;
        }
        else if ((panel_controls[param_1].type == 2) &&
            (panel_controls[param_1].tiles == -2)) {
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
            if ((param_2 & 4) != 0) goto function_end;
            FUN_0044d670(panel_controls[param_1].left, panel_controls[param_1].top,
                panel_controls[param_1].field_38,
                panel_controls[param_1].bottom + 1);
            return;
        }
        else if (panel_controls[param_1].type == 3) {
            if ((param_2 & 4) != 0) {
                FUN_0046f310(param_1, panel_controls[param_1].text_x,
                    &DAT_006dd500 + param_1 * 0x32,
                    panel_controls[param_1].field_20);
            }
            else {
                FUN_0046f310(param_1, panel_controls[param_1].text_x,
                    &DAT_006dd500 + param_1 * 0x32, panel_controls[param_1].field_20 | 2);
            }
            return;
        }
        if (panel_controls[param_1].field_14 == 0) {
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
            f.local_14 = f.local_14 + 1;
            if (0 < f.iVar2) {
                for (f.local_24 = 0; f.local_24 < f.iVar2; f.local_24 = f.local_24 + 1) {
                    f.local_10 = f.local_10 + 0x20;
                    FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
                }
            }
            f.local_14 = f.local_14 + 1;
            f.local_10 = f.local_10 + 0x20;
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
        }
        else if (panel_controls[param_1].type == -0x8000) {
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x14, 0x14, DAT_006f7350);
        }
        else {
            FUN_004097f0(f.local_14, f.local_10, f.iVar1, 0x3c, 0x2c, DAT_006f7374);
        }
        DAT_006dd4f8 = 0xb;
        if (panel_controls[param_1].type == 2) {
            f.local_18 = f.local_18 + 0x28;
            FUN_004039a0(&DAT_006dd500 + param_1 * 0x32, f.local_18, f.iVar1 + 8, 0xb);
        }
        else {
            f.local_18 = panel_controls[param_1].text_x + f.local_8;
            FUN_004039a0(&DAT_006dd500 + param_1 * 0x32, f.local_18,
                panel_controls[param_1].top + f.local_c + 8, 0xb);
        }
        if (panel_controls[param_1].field_30 != 0) {
            FUN_00405530(panel_controls[param_1].field_34 + f.local_18 - 1,
                panel_controls[param_1].top + f.local_c + 0x13,
                (panel_controls[param_1].field_30 | 0) +
                panel_controls[param_1].field_34 + f.local_18 - 1,
                panel_controls[param_1].top + f.local_c + 0x13, 10);
            FUN_00405530(panel_controls[param_1].field_34 + f.local_18,
                panel_controls[param_1].top + f.local_c + 0x14,
                (panel_controls[param_1].field_30 | 0) +
                panel_controls[param_1].field_34 + f.local_18,
                panel_controls[param_1].top + f.local_c + 0x14, 0xb);
        }
    }
    if ((param_2 & 4) != 0) goto function_end;
    FUN_0044d670(panel_controls[param_1].left, panel_controls[param_1].top,
        panel_controls[param_1].field_38,
        panel_controls[param_1].bottom + 1);
function_end:
    ;
}
