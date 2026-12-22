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
int find_driver(unsigned int team, unsigned int seat);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int play_music(int tune);
int draw_post_test_report_page(void);
int post_test_report_page_action(void);
int rand();

void show_post_test_report_page(void)
{
    struct frame {
        unsigned int hour_carry;
        int loop;
        unsigned int count;
        unsigned int seat;
        unsigned int local_10;
        int driver;
        unsigned int count_2;
    } f;

    f.loop = 0;
    f.hour_carry = 0;
    DAT_006ba645 = 0;
    f.count = (unsigned int)session_track.fastest_lap_minutes;
    f.count_2 = (unsigned int)session_track.fastest_lap_seconds;
    f.local_10 = (unsigned int)session_track.fastest_lap_fraction;
    for (; f.loop < 4; f.loop = f.loop + 1) {
        if (*(unsigned short *)(&DAT_0066d3e4 + f.loop * 10) == 9999) {
            f.local_10 = f.local_10 + (rand() * 2000) / 0x7fff;
            while ((int)f.local_10 >= 1000) {
                f.local_10 = f.local_10 - 1000;
                f.count_2 = f.count_2 + 1;
                if (f.count_2 == 0x3c) {
                    f.count_2 = 0;
                    f.count = f.count + 1;
                    if (f.count == 0x3c) {
                        f.count = 0;
                        f.hour_carry = f.hour_carry + 1;
                    }
                }
            }
            if ((rand() * 10) / 0x7fff == 0) {
                f.count_2 = f.count_2 - 1;
            }
            *(short *)(&DAT_0066d3e4 + f.loop * 10) = (short)f.count;
            *(short *)(&DAT_0066d3e6 + f.loop * 10) = (short)f.count_2;
            *(short *)(&DAT_0066d3e8 + f.loop * 10) = (short)f.local_10;
            f.seat = (unsigned int)((rand() << 2) / 0x7fff == 0);
            f.driver = find_driver((&DAT_0066d3e0)[f.loop * 10], f.seat) - 1;
            if ((char)drivers[f.driver].absence_races != 0) {
                f.driver = find_driver((&DAT_0066d3e0)[f.loop * 10], 1 - f.seat) - 1;
            }
            (&DAT_0066d3e2)[f.loop * 10] = (unsigned char)f.driver;
        }
    }
    play_music(0x22, 0);
    open_page((void *)draw_post_test_report_page, (void *)post_test_report_page_action, (void *)no_key_action);
    add_control(0, &DAT_0071c2e0, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
