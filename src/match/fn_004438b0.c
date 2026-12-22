// MATCH: exact
// Oracle function at virtual address 0x004438b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char chosen_circuit;
extern unsigned char chosen_country;
extern unsigned char edited_calendar;
extern unsigned int calendar_race;
extern unsigned short season_tracks;
extern unsigned int control_pictures;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_race_calendar_page(void);
int race_calendar_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);

void show_race_calendar_page(void)
{
    int i;

    i = 0;
    control_pictures = page_button_pictures + 0x400;
    load_file("contcanc.edy", control_pictures, 0x2940);
    calendar_race = 0;
    for (i = 0; i < 0x10; i = i + 1) {
        *(int *)(&edited_calendar + i * 4) = (int)(short)(&season_tracks)[i];
    }
    chosen_country = (&edited_calendar)[calendar_race * 4];
    chosen_circuit = chosen_country;
    open_page(draw_race_calendar_page, race_calendar_page_action, no_key_action);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (i = 0; i < 0x14; i = i + 1) {
        add_hotspot(0, (i % 5) * 0x51 + 0x19, (i / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    for (i = 0; i < 0x10; i = i + 1) {
        add_hotspot(1, 0x1d1, i * 0x10 + 0x75, 0x96, 0x10);
    }
    show_page(0);
}
