// MATCH: exact
// Oracle function at virtual address 0x00513690.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcpy
#include "car.h"
#include "chassis.h"

extern unsigned int pit_stops_context;
extern unsigned int network_mode;
extern unsigned short race_screen;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned int control_pictures;
extern unsigned int main_window;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern int control_count;
extern unsigned char damaged_components;
extern unsigned int chosen_repair;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int load_team_logo(void);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int activate_window(int window);
int store_window(int window, unsigned int handle);
int lower_windows_count(void);
int stop_waiting_cursor(void);
int pit_choice_is_fixed(int player, int slot);
int draw_pit_stops_page(void);
int pit_stops_page_key(void);
int pit_stops_page_action(void);
int remove_system_menu(void);
int memcpy();
int sprintf();
int strcpy();

void show_pit_stops_page(void)
{
    struct {
        int label;
        unsigned int loop;
        int saved;
        int x;
        int y;
        int threshold;
        char text[60];
        int dead;
    } frame;

    frame.loop = 0;
    frame.dead = 0;
    frame.threshold = 100;
    frame.saved = pit_stops_context;
    if (network_mode != 0) {
        remove_system_menu();
    }
    stop_waiting_cursor();
    lower_windows_count();
    activate_window(0);
    race_screen = 3;
    load_backdrop("dumgame.pcx", 0x104);
    load_team_logo();
    control_pictures = graphics_buffer;
    load_file("pitbutts.edy", control_pictures, 0xb9a0);
    memcpy((void *)(scratch_buffer + 0x7bc0), (void *)((int)&cars[page_choice_3]), 0x606);
    chosen_repair = 0xffffffff;
    if ((frame.saved != 0) && ((race_flags & 0x200) != 0)) {
        for (; frame.loop < 4; frame.loop = frame.loop + 1) {
            if ((chassis[page_choice_1][page_choice_2].condition[(unsigned int)(unsigned char)(&damaged_components)[frame.loop]] < 0x19) &&
                (chassis[page_choice_1][page_choice_2].condition[(unsigned int)(unsigned char)(&damaged_components)[frame.loop]] < frame.threshold)) {
                chosen_repair = frame.loop;
                frame.threshold = chassis[page_choice_1][page_choice_2].condition[(unsigned int)(unsigned char)(&damaged_components)[chosen_repair]];
            }
        }
    }
    open_page(draw_pit_stops_page, pit_stops_page_action, pit_stops_page_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    LoadStringA(app_instance, 0x1c93, &text_buffer, 0xff);
    frame.label = (int)&text_buffer;
    add_control(0, frame.label, 0x113, 0x6b, 2, 100, 1, 0, 0);
    if (pit_choice_is_fixed(page_choice_1, page_choice_2) == 0) {
        disable_control(control_count - 1);
    }
    if (cars[page_choice_3].fuel_laps < 0) {
        strcpy(frame.text, "0");
    }
    else {
        sprintf(frame.text, "%d", (int)cars[page_choice_3].fuel_laps);
    }
    add_text_field(0x65, 0x5f, 0x8d, 0x73, 0, 2, frame.text, 0);
    add_control(0, "", 0xa2, 0x5f, 2, 0, 0, 0, 8);
    add_control(0, "", 0x8e, 0x5f, 2, 0, 0, 0, 0x10);
    for (frame.loop = 0; (int)frame.loop < 8; frame.loop = frame.loop + 1) {
        add_control(0, "", 0x84, frame.loop * 0x16 + 0xde, 2, 0, 0, 0, 0x20);
    }
    frame.x = 0x38;
    frame.y = 0xab;
    for (frame.loop = 0; (int)frame.loop < 4; frame.loop = frame.loop + 1) {
        add_control(0, "", frame.x, frame.y, 1, 0, 0,
            0xd - (((cars[page_choice_3].pit_lap[frame.loop] ==
            0xff) ? -1 : 0) & 2), 0x8000);
        sprintf(frame.text, "%d",
            (unsigned int)cars[page_choice_3].pit_lap[frame.loop]);
        add_text_field(frame.x + 0x15, frame.y, frame.x + 0x3d, frame.y + 0x12, 0, 2, frame.text, 0);
        if (cars[page_choice_3].pit_lap[frame.loop] == 0xff) {
            disable_control(control_count - 1);
        }
        frame.x = frame.x + 0x4a;
    }
    add_control(0, "", 500, 0x199, 2, 0x401b, 1, 3, 0);
    add_control(0xc, "", 0x1ae, 0x199, 2, 0x20, 1, 5, 0);
    if ((session_type == 5) && ((race_flags & 0x200) != 0)) {
        if (chosen_repair == 0xffffffff) {
            dim_control(control_count - 1, 0);
        }
    }
    else {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(0, "", 0x23a, 0xd1, 0, 0, 0, 7, 0);
    add_control(0, "", 0x23a, 0x103, 0, 0, 0, 9, 0);
    add_control(0, "", 0x23a, 0x135, 0, 0, 0, 0xb, 0);
    add_control(0, "", 0x23a, 0x167, 0, 0, 0, 0x11, 0);
    if ((session_type == 5) && (session_started == 1)) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
        disable_control(control_count - 3);
        disable_control(control_count - 4);
        add_control(0, "", 0x23a, 0x167, 0, 0, 0, 0xd, 0);
    }
    else {
        add_control(0, "", 0x23a, 0x9f, 0, 0, 0, 0xd, 0);
    }
    if (cars[page_choice_3].status >= 8) {
        for (frame.loop = 2; (int)frame.loop < control_count; frame.loop = frame.loop + 1) {
            disable_control(frame.loop);
        }
    }
    show_page(0);
    store_window(0, main_window);
}
