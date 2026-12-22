// MATCH: exact
// Oracle function at virtual address 0x0052f410.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"

extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short DAT_00638bb0;
extern short DAT_00638cf0;
extern short focus_car;
extern unsigned char session_type;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
extern char text_buffer;
extern char title_buffer;
extern int main_window;
extern int app_instance;
unsigned char * driver_name(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d6d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int trim_name(int param_1, int param_2);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_00484bc0(int param_1);
int FUN_004875c0(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_004a1850(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
unsigned int FUN_0052fb30(int param_1, UINT param_2);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void FUN_0052f410(void)
{
    struct {
        int ss;
        int cc;
        int ff;
        int vv;
        int ii;
        int cccc;
        int sprite;
        char name[52];
        char message[52];
        char text[200];
        unsigned char first;
        unsigned char second;
    } frame;

    if ((network_mode != 0) && (network_player != 0)) {
        frame.first = (unsigned char)DAT_0067db2c;
        frame.second = (unsigned char)DAT_00638cf0;
        send_packet(0x39, 0, 0xfc, 0, &frame.first, 2);  }
    else {
        if (session_type != 5) {
            if ((session_type == 2) && (FUN_0052fb30((int)focus_car, 0x3b6e) == 0)) {
                return;
            }
            if ((*(short *)(focus_car * 0x606 + 6 + DAT_00638ba8) == 0x87) ||
                ((*(short *)(focus_car * 0x606 + 6 + DAT_00638ba8) == 0x82 ||
                (*(unsigned char *)(focus_car * 0x606 + 0x20 + DAT_00638ba8) <=
                *(unsigned char *)(focus_car * 0x606 + 0x22 - 1 + DAT_00638ba8))))) {
                if ((session_type == 1) || ((DAT_0066e508 & 8) != 0)) {
                    LoadStringA(app_instance, 0x240f, &text_buffer, 0xff);
                    frame.cccc = (int)&text_buffer;
                    strcpy(frame.message, frame.cccc);
                }
                else if (session_type == 2) {
                    LoadStringA(app_instance, 0x240e, &text_buffer, 0xff);
                    frame.ii = (int)&text_buffer;
                    strcpy(frame.message, frame.ii);
                }
                else {
                    LoadStringA(app_instance, 0x2410, &text_buffer, 0xff);
                    frame.vv = (int)&text_buffer;
                    strcpy(frame.message, frame.vv);
                }
                trim_name((int)driver_name((int)*(short *)(focus_car * 0x606 + 0x22 + DAT_00638ba8)), (int)frame.name);
                LoadStringA(app_instance, 0x1bf5, &text_buffer, 0xff);
                frame.ff = (int)&text_buffer;
                sprintf(frame.text, frame.ff, frame.name, frame.message);
                if ((network_mode != 0) && (network_player == 0) &&
                    (*(short *)(focus_car * 0x606 + 0x24 + DAT_00638ba8) != network_player)) {
                    LoadStringA(app_instance, 0x1bf6, &title_buffer, 0xff);
                    frame.cc = (int)&title_buffer;
                    FUN_00531b40((int)cars[focus_car].team, main_window,
                        frame.text, frame.cc, 0);
                }
                else {
                    LoadStringA(app_instance, 0x1bf6, &title_buffer, 0xff);
                    frame.ss = (int)&title_buffer;
                    FUN_0044d6d0(main_window, frame.text, frame.ss, 0);
                }
            }
            else if ((cars[focus_car].state == 0x8d) &&
                (cars[focus_car].status < 8)) {
                frame.sprite = 0x82;
                restore_area((int)cars[focus_car].x,
                    (int)cars[focus_car].y, 0xc, 0xc);
                if ((cars[focus_car].lap == 0) &&
                    (cars[focus_car].status < 8)) {
                    cars[focus_car].track_position = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].x = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].y = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].heading = (&DAT_00638bb0)[frame.sprite] * 2;
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].lane_target = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].lane_offset =
                        cars[focus_car].lane_target;
                    cars[focus_car].stop_counter = 0;
                    cars[focus_car].field_512 = 0;
                    show_area((int)cars[focus_car].x,
                        (int)cars[focus_car].y, 0xc, 0xc);
                }
                cars[focus_car].laps_since_pit = 0;
                DAT_0066e508 = DAT_0066e508 & 0xff7f;
                FUN_004a1850();
                FUN_00489aa0((int)DAT_0067db2c, (int)DAT_00638cf0);
                if ((network_mode != 0) && (network_player == 0)) {
                    FUN_00532960(0, 0, 0x74, (int)focus_car, 0);
                }
                FUN_00484bc0((int)focus_car);
                FUN_00482840(0x80, 1);
                FUN_004f7d80(0, main_window);
                FUN_004875c0();
            }
        }
    }
}
