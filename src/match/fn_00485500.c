// MATCH: exact
// Oracle function at virtual address 0x00485500.

#include "car.h"

extern int network_mode;
extern short car_count;
extern char DAT_0066d3b2;
extern int active_control;
extern char DAT_00718788;
char FUN_00403630(int param_1, int param_2, int param_3, int param_4);
int show_race_page(void);
void show_page(int param_1);
int draw_pick_car_on_track_page(void);
int show_car_details_panel(unsigned int param_1);
unsigned int FUN_00485fc0(int param_1);
int resume_race_clock(void);
int restore_window(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_00485500(void)
{
    struct {
        int packettype;
        int packetzero;
        int index;
    } frame;

    switch (active_control) {
    case 1:
        for (frame.index = (int)car_count - 1; frame.index >= 0; frame.index = frame.index - 1) {
            if (FUN_00485fc0(frame.index) != 0) {
                if (FUN_00403630(cars[frame.index].x - 1,
                    cars[frame.index].y - 1,
                    cars[frame.index].x + 0x11,
                    cars[frame.index].y + 0xc) != 0) {
                    show_car_details_panel(frame.index);
                    break;
                }
            }
        }
        break;
        DAT_00718788++;
        if ((int)(char)DAT_00718788 >= 2) {
            DAT_00718788 = 0;
        }
        draw_pick_car_on_track_page();
        show_page(0);
        break;
    default:
        DAT_0066d3b2 = 0;
        if (network_mode != 0) {
            frame.packettype = 6;
            frame.packetzero = 0;
            send_packet(0x1d, 0, 0xfe, 0, &frame.packettype, 8);
        }
        show_race_page();
        restore_window(0);
        resume_race_clock();
        break;
    }
}
