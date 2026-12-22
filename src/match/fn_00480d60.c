// MATCH: exact
// Oracle function at virtual address 0x00480d60.

#include "window.h"
#include "car.h"

extern char draw_race_page[];
extern short focus_car;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern unsigned char DAT_00661100;
extern unsigned char session_type;
extern int page_draw;
extern int pressed_key;
extern int current_window;
extern int update_race_panel();
extern int FUN_004f6460();
extern int FUN_004f6650();
extern int send_packet();
extern int car_is_running();

void FUN_00480d60(void)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (page_draw == (int)draw_race_page && current_window == 0) {
        switch (pressed_key) {
        case 0x25:
            DAT_00661100 = DAT_00661100 - 8 > 8 ? DAT_00661100 - 8 : 8;
            update_race_panel(0x20, 1);
            _f.local_14 = 0;
            _f.local_10 = 0x6d;
            _f.local_c = DAT_00661100;
            send_packet(0x33, 0, 0xfe, 0, (int)&_f.local_14, 0xc);
            break;
        case 0x27:
            DAT_00661100 = DAT_00661100 + 8 < 0x38 ? DAT_00661100 + 8 : 0x38;
            update_race_panel(0x20, 1);
            _f.local_20 = 0;
            _f.local_1c = 0x6d;
            _f.local_18 = DAT_00661100;
            send_packet(0x33, 0, 0xfe, 0, (int)&_f.local_20, 0xc);
            break;
        }
    }
    else {
        if (windows[current_window].kind == 1) {
            switch (pressed_key) {
            case 0x27:
                if (DAT_00645fe0 != 0) {
                    DAT_00645fe2 = focus_car;
                }
                DAT_00645fe0 = 0;
                _f.local_8 = DAT_00645fe2;
                _f.local_4 = _f.local_8;
                do {
                    _f.local_8++;
                    if (_f.local_8 >= 0x27) {
                        _f.local_8 = 0;
                    }
                    if (cars[_f.local_8].status == session_type && car_is_running(_f.local_8) != 0) {
                        goto LAB_00480f46;
                    }
                } while (_f.local_8 != _f.local_4);
            LAB_00480f46:
                ;
                DAT_00645fe2 = _f.local_8;
                FUN_004f6460();
                FUN_004f6650();
                break;
            case 0x25:
                if (DAT_00645fe0 != 0) {
                    DAT_00645fe2 = focus_car;
                }
                DAT_00645fe0 = 0;
                _f.local_8 = DAT_00645fe2;
                _f.local_4 = _f.local_8;
                do {
                    _f.local_24 = _f.local_8;
                    _f.local_8--;
                    if (_f.local_24 <= 0) {
                        _f.local_8 = 0x26;
                    }
                    if (cars[_f.local_8].status == session_type && car_is_running(_f.local_8) != 0) {
                        goto LAB_00481003;
                    }
                } while (_f.local_8 != _f.local_4);
            LAB_00481003:
                ;
                DAT_00645fe2 = _f.local_8;
                FUN_004f6460();
                FUN_004f6650();
                break;
            }
            pressed_key = 0;
        }
    }
}
