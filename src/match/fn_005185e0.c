// MATCH: exact
// Oracle function at virtual address 0x005185e0.

#include "car.h"

extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern short DAT_00651b78;
extern char DAT_0066d110[];
extern short car_count;
extern short DAT_0066d26c;
extern short DAT_0066d408;
extern unsigned char session_type;
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int load_backdrop();
extern int FUN_0050b630();
extern int FUN_00527180();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_005185e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_dc = 0x80;
    _f.local_e4 = 0x15a;
    _f.local_d8 = 0x15a;
    _f.local_ec = 0;
    _f.local_f0 = -1;
    _f.local_e0 = -1;
    DAT_00651b78 = *(short *)(DAT_00638818 + page_choice_1 * 0xe);
    DAT_0066d26c = *(short *)(DAT_0063881a + page_choice_1 * 0xe);
    DAT_0066d408 = *(short *)(DAT_0063881c + page_choice_1 * 0xe);
    load_backdrop("pitboard.pcx", 0x34);
    text_colour = 0xb;
    FUN_0050b630((int)DAT_0066d110, _f.local_dc, _f.local_e4);
    LoadStringA(app_instance, 0x23bd, (int)text_buffer, 0xff);
    _f.local_f4 = (int)text_buffer;
    sprintf((int)_f.local_cc, _f.local_f4, FUN_00527180(page_choice_1));
    _f.local_e4 += 0x19;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    if (session_type == 5) {
        _f.local_d0 = cars[page_choice_1].position + 1;
        LoadStringA(app_instance, 0x23be, (int)text_buffer, 0xff);
        _f.local_f8 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_f8, _f.local_d0);
        _f.local_e4 += 0x1b;
        FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    }
    else {
        _f.local_e4 += 0x1b;
    }
    _f.local_e8 = *(short *)(DAT_00638818 + page_choice_1 * 0xe);
    _f.local_4 = *(short *)(DAT_0063881a + page_choice_1 * 0xe);
    _f.local_d4 = *(short *)(DAT_0063881c + page_choice_1 * 0xe);
    LoadStringA(app_instance, 0x23bf, (int)text_buffer, 0xff);
    _f.local_fc = (int)text_buffer;
    sprintf((int)_f.local_cc, _f.local_fc, _f.local_e8, _f.local_4, _f.local_d4);
    _f.local_e4 += 0x1a;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    _f.local_d0 = cars[page_choice_1].position;
    for (_f.local_ec = 0; (car_count + 0) > _f.local_ec; _f.local_ec++) {
        if (cars[_f.local_ec].position == _f.local_d0 - 1) {
            _f.local_f0 = _f.local_ec;
        }
        else {
            if (cars[_f.local_ec].position == _f.local_d0 + 1) {
                _f.local_e0 = _f.local_ec;
            }
        }
    }
    _f.local_dc = 0xd8;
    _f.local_e4 = 0x158;
    if (_f.local_f0 != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c0, (int)text_buffer, 0xff);
        _f.local_100 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_100, FUN_00527180(_f.local_f0));
    }
    else {
        LoadStringA(app_instance, 0x23c2, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_104);
    }
    _f.local_e4 += 0x1b;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    if (_f.local_e0 != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c1, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_108, FUN_00527180(_f.local_e0));
    }
    else {
        LoadStringA(app_instance, 0x23c3, (int)text_buffer, 0xff);
        _f.local_10c = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_10c);
    }
    _f.local_e4 += 0x1b;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
}
