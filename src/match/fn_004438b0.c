// MATCH: exact
// Oracle function at virtual address 0x004438b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006973d8;
extern unsigned char DAT_006973d9;
extern unsigned char DAT_006973f0;
extern unsigned int DAT_0069c8fc;
extern unsigned short season_tracks;
extern unsigned int control_pictures;
extern int page_button_pictures;
extern unsigned char DAT_007171f8;
extern unsigned char DAT_007171fc;
extern char s_contcanc_edy_007171e8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int draw_race_calendar_page(void);
int race_calendar_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);

void show_race_calendar_page(void)
{
    int local_8;

    local_8 = 0;
    control_pictures = page_button_pictures + 0x400;
    load_file(s_contcanc_edy_007171e8, control_pictures, 0x2940);
    DAT_0069c8fc = 0;
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        *(int *)(&DAT_006973f0 + local_8 * 4) = (int)(short)(&season_tracks)[local_8];
    }
    DAT_006973d9 = (&DAT_006973f0)[DAT_0069c8fc * 4];
    DAT_006973d8 = DAT_006973d9;
    open_page(draw_race_calendar_page, race_calendar_page_action, no_key_action);
    add_control(0, &DAT_007171f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_007171fc, 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        add_hotspot(0, (local_8 % 5) * 0x51 + 0x19, (local_8 / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        add_hotspot(1, 0x1d1, local_8 * 0x10 + 0x75, 0x96, 0x10);
    }
    show_page(0);
}
