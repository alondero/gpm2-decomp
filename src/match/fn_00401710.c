// MATCH: exact
// Oracle function at virtual address 0x00401710.

#include "window.h"

extern char no_key_action[];
extern char DAT_0046ac90[];
extern char DAT_004d62f0[];
extern int DAT_0053e000;
extern int DAT_0057b2d2;
extern int network_mode;
extern int DAT_005b03ec;
extern int DAT_005caf60;
extern char DAT_005caf64;
extern char commentary_text[];
extern char DAT_005caf80[];
extern int DAT_0061b23c;
extern int DAT_0061b258;
extern int page_right_click;
extern int page_draw;
extern unsigned short game_options;
extern int mouse_x;
extern int mouse_y;
extern int DAT_006dacd0;
extern char text_buffer[];
extern int DAT_006e5710;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int memory_dc;
extern int palette;
extern int window_handle;
extern unsigned char DAT_00715004;
extern int DAT_00715054;
extern int pressed_key;
extern int DAT_0071755c;
extern int DAT_00717608;
extern int DAT_0071b1cc;
extern int current_window;
extern int DAT_0071b950;
extern int DAT_0071b954;
extern int DAT_0071b96c;
extern int FUN_00402590();
extern int __stdcall FUN_00402730(int, int, int, int);
extern int FUN_00402a10();
extern int FUN_00402ac0();
extern int FUN_00406ec0();
extern int FUN_00407030();
extern int FUN_004070e0();
extern int FUN_004072a0();
extern int FUN_00407300();
extern int FUN_004080c0();
extern int FUN_004081c0();
extern int FUN_00408740();
extern int advance_game();
extern int FUN_0040a840();
extern int FUN_0040ad20();
extern int FUN_0040fba0();
extern int FUN_004114f0();
extern int FUN_00411a40();
extern int load_backdrop();
extern int save_screen();
extern int show_message();
extern int FUN_0044dee0();
extern int show_page_busy();
extern int FUN_0044f520();
extern int FUN_0044f6e0();
extern int FUN_0044f7b0();
extern int FUN_0044fa20();
extern int FUN_0044fa80();
extern int FUN_0046f960();
extern int FUN_00470100();
extern int FUN_004ac150();
extern int FUN_004b2e70();
extern int FUN_004b3930();
extern int FUN_004b3970();
extern int FUN_004b3a50();
extern int FUN_004b81e0();
extern int FUN_004e0fa0();
extern int FUN_004ed300();
extern int FUN_004f5540();
extern int FUN_004f55b0();
extern int store_window();
extern int restore_window();
extern int centre_window();
extern int FUN_00505030();
extern int FUN_005050f0();
extern int FUN_005051e0();
extern int FUN_005068a0();
extern int FUN_00509970();
extern int FUN_0050ab30();
extern int FUN_0050ab80();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int _stricmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();

int __stdcall FUN_00401710(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        char local_138[8];
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        char local_120[2];
        char local_11e[198];
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        char local_44[64];
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_0071b1cc != 0 && DAT_005b03ec == 0) {
        return FUN_00402730(param_1, param_2, param_3, param_4);
    }
    switch (param_2 & 0xffff) {
    case 0x200:
        if ((param_1 + 0) == window_handle) {
            mouse_x = param_4 & 0xffff;
            mouse_y = (unsigned int)param_4 >> 0x10 & 0xffff;
            if (ui_mode == 0xa) {
                FUN_004070e0();
            }
            else {
                if (ui_mode == 0xb) {
                    FUN_0044f7b0();
                }
                else {
                    if (ui_mode == 2) {
                        FUN_0040ad20();
                    }
                }
            }
        }
        return 0;
    case 0x204:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        mouse_x = param_4 & 0xffff;
        mouse_y = (unsigned int)param_4 >> 0x10 & 0xffff;
        (*(int (*)())page_right_click)();
        return 0;
    case 0x44:
        if (network_mode == 0x63 || network_mode == 1) {
            FUN_00509970();
        }
        break;
    case 0x233:
        _f.local_128 = param_3;
        DragQueryFileA(_f.local_128, 0, (int)_f.local_120, 0xc8);
        _f.local_124 = strlen((int)_f.local_120) - 4;
        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".csu") == 0) {
            if (page_draw == (int)DAT_0046ac90) {
                FUN_004ac150(0x200, (int)_f.local_120);
                show_page_busy(0);
            }
            else {
                LoadStringA(app_instance, 0x3b02, (int)text_buffer, 0xff);
                _f.local_158 = (int)text_buffer;
                show_message(main_window, _f.local_158, "Grand Prix Manager 2", 0);
            }
        }
        else {
            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".pcx") == 0) {
                load_backdrop((int)_f.local_120, 0);
                if (page_draw == (int)DAT_004d62f0) {
                    save_screen();
                    FUN_005068a0(0xfe, (int)_f.local_120, 0xfd);
                }
                else {
                    save_screen();
                }
            }
            else {
                if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".fli") == 0) {
                    FUN_004ed300((int)_f.local_120, "NULL", 0xa, 0x9b, 0x7e, 0, (int)no_key_action);
                }
                else {
                    if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".wav") == 0) {
                        strcpy((int)commentary_text, (int)_f.local_120);
                        _f.local_48 = strchr((int)commentary_text, 0);
                        *(char *)(_f.local_48) = 0x21;
                        _f.local_48++;
                        *(char *)(_f.local_48) = 0;
                        for (_f.local_58 = 0; _f.local_58 < 0x14; _f.local_58++) {
                            *(char *)(commentary_text + _f.local_58) = *(char *)(DAT_005caf80 + _f.local_58);
                        }
                        DAT_005caf60 = 0;
                        FUN_004b2e70(0x32, 0);
                    }
                    else {
                        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".txt") == 0 || _stricmp((int)(&((char *)&_f)[_f.local_124 + 0x3a]), ".c") == 0) {
                            FUN_0040fba0(0xb);
                            FUN_004e0fa0((int)_f.local_120, 0xa, 0xa, 0, 0xa);
                        }
                        else {
                            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".cht") == 0) {
                            }
                            else {
                                FUN_004114f0((int)_f.local_120);
                            }
                        }
                    }
                }
            }
        }
        DragFinish(_f.local_128);
        break;
    case 0x48:
        switch ((unsigned int)param_3) {
        case 1:
            return -1;
        case 2:
        case 3:
            return 0;
        }
        break;
    case 0x202:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        mouse_x = param_4 & 0xffff;
        mouse_y = (unsigned int)param_4 >> 0x10 & 0xffff;
        switch (ui_mode) {
        case 2:
            advance_game(0xd);
            break;
        case 0xb:
            FUN_0044f6e0();
            break;
        case 0xa:
            FUN_00407030();
            break;
        }
        return 0;
    case 0x201:
        mouse_x = param_4 & 0xffff;
        mouse_y = (unsigned int)param_4 >> 0x10 & 0xffff;
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 2:
            advance_game(0);
            break;
        case 0xc:
            FUN_00470100();
            break;
        case 0xb:
            FUN_0044f520();
            break;
        case 0xa:
            FUN_00406ec0();
            break;
        }
        return 0;
    case 0x102:
        return 0;
    case 0x101:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xa:
            FUN_004072a0();
            break;
        case 0xb:
            FUN_0044fa20();
            break;
        }
        return 0;
    case 0x100:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xc:
            pressed_key = param_3;
            FUN_0046f960();
            break;
        case 2:
            if (param_3 != 0) {
                advance_game(param_3);
            }
            break;
        case 0xb:
            pressed_key = param_3;
            FUN_0044fa80();
            break;
        case 0xa:
            pressed_key = param_3;
            FUN_00407300();
            break;
        }
        if (network_mode != 0 && DAT_0071b954 != 0 && (DAT_0071b950 + 0) == param_3) {
            if (FUN_005051e0() == 0) {
                FUN_005050f0();
            }
            if (DAT_0071b96c != 0) {
                centre_window(DAT_0057b2d2, main_window);
            }
            BringWindowToTop(DAT_0057b2d2);
            pressed_key = 0;
        }
        return 0;
    case 1:
        app_instance = *(int *)(param_4 + 4);
        GetWindowRect(param_1, (int)&_f.local_148);
        GetWindowRect(GetDesktopWindow(), (int)_f.local_138);
        if (_f.local_130 > 0x280) {
            _f.local_12c -= 0x26;
        }
        MoveWindow(param_1, _f.local_130 - 0x280 >> 1, _f.local_12c - (_f.local_13c - _f.local_144) >> 1, _f.local_140 - _f.local_148, _f.local_13c - _f.local_144, 0);
        if (DAT_0071755c == 1) {
            _f.local_14c = param_4;
            if (*(int *)(_f.local_14c + 0x14) < 0x258) {
                *(int *)(_f.local_14c + 0x14) = 0xc8;
            }
        }
        return 0;
    case 0x3b9:
        if (param_3 == 1) {
            DAT_0061b23c = 0;
        }
        FUN_004b3a50(param_4 & 0xffff);
        break;
    case 0x113:
        FUN_00402ac0(param_3);
        return 0;
    case 0x14:
        return 0;
    case 6:
        if (DAT_00715004 == 1 || DAT_00717608 != 0) {
            return 0;
        }
        switch (DAT_0071755c) {
        default:
            if (param_3 == 1 || param_3 == 2) {
                restore_window(0);
                SetFocus(param_1);
            }
            else {
                if ((param_1 + 0) == window_handle) {
                    store_window(0, main_window);
                    window_handle = 0;
                    current_window = 0;
                }
            }
            break;
        }
        break;
    case 0x112:
        if (FUN_00402590(param_4, param_3) != 0) {
            break;
        }
        else {
            return 0;
        }
        break;
    case 0x1c:
        DAT_0053e000 = param_3;
        if (DAT_0053e000 == 0) {
            DAT_006e5710 = 0;
            FUN_004f5540();
            if (ui_mode == 2) {
                FUN_0040a840();
            }
            if ((game_options & 1) != 0) {
                FUN_004b3930();
                DAT_0061b23c = 1;
            }
            FUN_004081c0();
        }
        else {
            if (DAT_00715004 == 0) {
                FUN_004f55b0();
            }
            FUN_004080c0();
            SetFocus(main_window);
            if (DAT_00715054 == 0) {
                FUN_0044dee0(DAT_0053e000);
                if (palette != 0) {
                    _f.local_150 = GetDC(param_1);
                    FUN_00408740(_f.local_150, palette, 0);
                    ReleaseDC(param_1, _f.local_150);
                }
            }
            if ((game_options & 1) != 0 && DAT_005caf64 == 1) {
                DAT_0061b23c = 0;
                DAT_0061b258 = 0;
                DAT_005caf60 = 0;
                FUN_004b81e0("ACTIVATEAPP");
                FUN_004b3970();
            }
            DAT_006e5710 = 1;
        }
        break;
    case 5:
        if (param_3 == 1) {
            FUN_004f5540();
        }
        return 0;
    case 2:
        FUN_00402a10();
        FUN_0050ab30();
        return 0;
    case 0x10:
        if (ui_mode == 2) {
            FUN_0040a840();
        }
        FUN_00411a40();
        return 0;
    case 0x311:
        if ((param_1 + 0) == param_3) {
            break;
        }
    case 0x46:
        _f.local_4 = param_4;
        break;
    case 0x24:
        _f.local_54 = param_4;
        *(int *)(_f.local_54 + 0x18) = 0x280;
        *(int *)(_f.local_54 + 0x20) = *(int *)(_f.local_54 + 0x18);
        *(int *)(_f.local_54 + 0x1c) = 0x1e0;
        *(int *)(_f.local_54 + 0x24) = *(int *)(_f.local_54 + 0x1c);
        return 0;
    case 0x30f:
        _f.local_50 = GetDC(param_1);
        _f.local_4c = FUN_00408740(DAT_006dacd0, palette, 0);
        ReleaseDC(param_1, _f.local_50);
        if (_f.local_4c != 0) {
            InvalidateRect(param_1, 0, 1);
        }
        return _f.local_4c;
    case 0xf:
        _f.local_50 = BeginPaint(param_1, (int)_f.local_44);
        if (palette != 0) {
            FUN_00408740(_f.local_50, palette, 0);
        }
        if (memory_dc != 0) {
            WinGBitBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, windows[0].memory_dc, 0, 0);
        }
        EndPaint(param_1, (int)_f.local_44);
        return 0;
    case 0x46b:
        _f.local_154 = strchr(param_4, 0) + 1;
        FUN_00505030(param_4, _f.local_154);
        free(param_4);
        return 0;
    case 0x84:
        ;
    case 0x85:
        ;
    }
    return DefWindowProcA(param_1, param_2 & 0xffff, param_3, param_4);
}
