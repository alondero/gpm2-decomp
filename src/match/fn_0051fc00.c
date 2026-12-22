// MATCH: exact
// Oracle function at virtual address 0x0051fc00.

#include "track.h"
#include "driver.h"

extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
extern unsigned char DAT_006ba645;
extern unsigned char DAT_0071c2e0;
int no_key_action(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int play_music(int param_1);
int draw_post_test_report_page(void);
int post_test_report_page_action(void);
int rand();

void show_post_test_report_page(void)
{
    struct frame {
        unsigned int hour_carry;
        int loop;
        unsigned int local_18;
        unsigned int local_14;
        unsigned int local_10;
        int local_c;
        unsigned int local_8;
    } f;

    f.loop = 0;
    f.hour_carry = 0;
    DAT_006ba645 = 0;
    f.local_18 = (unsigned int)session_track.fastest_lap_minutes;
    f.local_8 = (unsigned int)session_track.fastest_lap_seconds;
    f.local_10 = (unsigned int)session_track.fastest_lap_fraction;
    for (; f.loop < 4; f.loop = f.loop + 1) {
        if (*(unsigned short *)(&DAT_0066d3e4 + f.loop * 10) == 9999) {
            f.local_10 = f.local_10 + (rand() * 2000) / 0x7fff;
            while ((int)f.local_10 >= 1000) {
                f.local_10 = f.local_10 - 1000;
                f.local_8 = f.local_8 + 1;
                if (f.local_8 == 0x3c) {
                    f.local_8 = 0;
                    f.local_18 = f.local_18 + 1;
                    if (f.local_18 == 0x3c) {
                        f.local_18 = 0;
                        f.hour_carry = f.hour_carry + 1;
                    }
                }
            }
            if ((rand() * 10) / 0x7fff == 0) {
                f.local_8 = f.local_8 - 1;
            }
            *(short *)(&DAT_0066d3e4 + f.loop * 10) = (short)f.local_18;
            *(short *)(&DAT_0066d3e6 + f.loop * 10) = (short)f.local_8;
            *(short *)(&DAT_0066d3e8 + f.loop * 10) = (short)f.local_10;
            f.local_14 = (unsigned int)((rand() << 2) / 0x7fff == 0);
            f.local_c = find_driver((&DAT_0066d3e0)[f.loop * 10], f.local_14) - 1;
            if ((char)drivers[f.local_c].absence_races != 0) {
                f.local_c = find_driver((&DAT_0066d3e0)[f.loop * 10], 1 - f.local_14) - 1;
            }
            (&DAT_0066d3e2)[f.loop * 10] = (unsigned char)f.local_c;
        }
    }
    play_music(0x22, 0);
    open_page((void *)draw_post_test_report_page, (void *)post_test_report_page_action, (void *)no_key_action);
    add_control(0, &DAT_0071c2e0, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
