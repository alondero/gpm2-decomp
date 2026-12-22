// MATCH: exact
// Oracle function at virtual address 0x00450ad0.

#include "control.h"

extern char DAT_006909f8[];
extern int page_flags;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern int page_event;
extern char ui_mode;
extern int main_window;
extern int icon_bar_pictures;
extern int panel_flags;
extern int panel_event;
extern char active_control[];
extern int DAT_00717614;
extern unsigned char DAT_0071761c;
extern char DAT_00717620;
extern int draw_picture();
extern int show_area();
extern int FUN_00451200();
extern int FUN_00451550();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void icon_bar_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (page_controls[*(int *)active_control].value > 0xc8) {
        if (ui_mode == 0xa ? panel_event == 4 : page_event == 4) {
            if ((DAT_00695ef4 + 0) == DAT_00695f0c && DAT_00695ef4 != -1) {
                _f.local_4 = 1;
            }
            else {
                _f.local_4 = 0;
            }
            FUN_00451550();
            if (DAT_00695ef4 != -1) {
                draw_picture(page_controls[*(int *)DAT_006909f8].pressed_picture, page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14);
            }
            if (_f.local_4 != 0) {
                *(int *)DAT_006909f8 = DAT_00695ef4 + 1;
                if (*(int *)DAT_006909f8 >= 0 && *(int *)DAT_006909f8 <= 0x30) {
                    if (*(int *)DAT_006909f8 == 0x2a) {
                        *(int *)DAT_006909f8 = DAT_0071761c;
                        DAT_0071761c = DAT_00717620;
                        DAT_00717620 = *(char *)DAT_006909f8;
                    }
                    else {
                        DAT_0071761c = DAT_00717620;
                        DAT_00717620 = *(char *)DAT_006909f8;
                    }
                    FUN_00451200(*(int *)DAT_006909f8);
                }
                DAT_00695ef4 = -1;
                return;
            }
            else {
                DAT_00695ef4 = -1;
            }
        }
        if (ui_mode == 0xa ? panel_event == 1 : page_event == 1) {
            _f.local_8 = *(int *)active_control;
            FUN_00451550();
            *(int *)active_control = _f.local_8;
            SetTimer(main_window, 0xc, 0x1f4, 0);
            DAT_00695f0c = page_controls[*(int *)active_control].value - 0xc9;
            DAT_00692f64 = page_controls[*(int *)active_control].left;
            DAT_00692f68 = page_controls[*(int *)active_control].top;
            DAT_00717614 = 1;
        }
        if (ui_mode == 0xa ? panel_event == 5 : page_event == 5) {
            DAT_00695ef4 = page_controls[*(int *)active_control].value - 0xc9;
            DAT_00695f0c = DAT_00695ef4;
            *(int *)DAT_006909f8 = *(int *)active_control;
            DAT_00692f64 = page_controls[*(int *)active_control].left;
            DAT_00692f68 = page_controls[*(int *)active_control].top;
            DAT_00717614 = 1;
        }
        if (((ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) || (ui_mode == 0xa ? panel_event == 5 : page_event == 5)) && DAT_00695ef4 != -1 && (DAT_00695ef4 + 0) == DAT_00695f0c && !(ui_mode == 0xa ? panel_event == 3 : page_event == 3)) {
            draw_picture(page_controls[*(int *)DAT_006909f8].picture, page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14, icon_bar_pictures);
            show_area(page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14);
        }
        if (ui_mode == 0xa ? panel_event == 3 : page_event == 3) {
            FUN_00451550();
            if (DAT_00695ef4 != -1 && (DAT_00695ef4 + 0) == DAT_00695f0c) {
                draw_picture(page_controls[*(int *)DAT_006909f8].pressed_picture, page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[*(int *)DAT_006909f8].left, page_controls[*(int *)DAT_006909f8].top, 0x14, 0x14);
            }
        }
    }
    else {
        if (page_controls[*(int *)active_control].value > 0x64) {
            *(int *)active_control = page_controls[*(int *)active_control].value - 0x64;
            if (*(int *)active_control >= 0 && *(int *)active_control <= 0x30) {
                if (*(int *)active_control == 0x2a) {
                    *(int *)active_control = DAT_0071761c;
                    DAT_0071761c = DAT_00717620;
                    DAT_00717620 = *(char *)active_control;
                }
                else {
                    DAT_0071761c = DAT_00717620;
                    DAT_00717620 = *(char *)active_control;
                }
                FUN_00451200(*(int *)active_control);
            }
        }
    }
}
