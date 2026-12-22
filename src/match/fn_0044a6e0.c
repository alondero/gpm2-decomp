// MATCH: exact
// Oracle function at virtual address 0x0044a6e0.

#include "control.h"

extern int page_flags;
extern char DAT_00692f9c[];
extern int page_event;
extern int DAT_00697444;
extern int DAT_0069c8bc;
extern int DAT_0069c8f8;
extern char DAT_0069c93e;
extern unsigned char DAT_0069c948;
extern unsigned char DAT_0069c990;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern char DAT_00716fc0[];
extern int active_control;
extern int close_panel();
extern int FUN_004074b0();
extern int FUN_0044a590();
extern int FUN_0044ac00();
extern int FUN_0044ac50();

void toolbar_menu_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int control_value;
        int control_value_2;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_0069c93e;
    if (ui_mode == 0xa) {
        _f.control_value_2 = panel_controls[panel_control].value;
    }
    else {
        _f.control_value_2 = page_controls[active_control].value;
    }
    if (_f.control_value_2 > 0x14) {
        if (ui_mode == 0xa) {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        switch (_f.control_value) {
        case 0x15:
            if (DAT_0069c93e == -1) {
                DAT_0069c93e = *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1;
            }
            else {
                if (DAT_0069c93e > 0) {
                    DAT_0069c93e--;
                }
            }
            break;
        case 0x16:
            if (DAT_0069c93e == -1) {
                DAT_0069c93e = 0;
            }
            else {
                if (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 > DAT_0069c93e) {
                    DAT_0069c93e++;
                }
            }
            break;
        case 0x18:
            DAT_0069c93e = 0xff;
        case 0x17:
            close_panel(0);
            FUN_0044ac50(DAT_00697444, 2);
            (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
            return;
        }
        DAT_0069c8f8 = 1;
        if (DAT_0069c93e != _f.local_4) {
            DAT_0069c93e = (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 < DAT_0069c93e ? *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 : DAT_0069c93e) > -1 ? (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 < DAT_0069c93e ? *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 : DAT_0069c93e) : -1;
            if (_f.local_4 != -1) {
                FUN_0044a590(_f.local_4, 1);
            }
            if (DAT_0069c93e != -1) {
                FUN_0044a590(DAT_0069c93e, 1);
            }
        }
    }
    else {
        if (ui_mode == 0xa ? panel_event == 1 : page_event == 1) {
            panel_control = FUN_004074b0();
            if (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) > panel_control) {
                if (ui_mode == 0xa) {
                    DAT_0069c93e = *(char *)(DAT_006e574c + (panel_control << 6));
                }
                else {
                    DAT_0069c93e = *(char *)(DAT_00692f9c + (active_control << 6));
                }
                DAT_0069c948 = 1;
            }
            else {
                DAT_0069c93e = 0xff;
                DAT_0069c948 = 1;
            }
            if (ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) {
                DAT_0069c8f8 = 1;
            }
        }
        else {
            if (ui_mode == 0xa ? panel_event == 3 : page_event == 3) {
                DAT_0069c93e = 0xff;
            }
        }
        if (ui_mode == 0xa ? panel_event == 5 : page_event == 5) {
            DAT_0069c8f8 = 1;
            if (DAT_0069c93e == -1) {
                FUN_0044ac00();
                (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
                return;
            }
        }
        if (_f.local_4 != -1) {
            FUN_0044a590(_f.local_4, 1);
        }
        if (DAT_0069c93e != -1) {
            FUN_0044a590(DAT_0069c93e, 1);
        }
        if ((ui_mode == 0xa ? panel_event == 4 : page_event == 4) && DAT_0069c948 == 1 && DAT_0069c8f8 != 0) {
            FUN_0044ac00();
            (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
        }
    }
}
