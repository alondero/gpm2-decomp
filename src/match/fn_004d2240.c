// MATCH: exact
// Oracle function at virtual address 0x004d2240.

#include "control.h"

extern unsigned int text_field_right;
extern unsigned int text_field_bottom;
extern unsigned char page_text;
extern unsigned char DAT_00690a42;
extern unsigned int page_choice_1;
extern unsigned int mouse_x;
extern unsigned int mouse_y;
extern unsigned char ui_mode;
extern unsigned int control_count;
extern unsigned char DAT_00719f48;
extern unsigned char DAT_00719f4c;
extern unsigned char DAT_00719f50;
extern unsigned char DAT_00719f54;
extern unsigned char DAT_00719f60;
extern unsigned char DAT_00719f64;
extern unsigned char DAT_00719f68;
extern unsigned char DAT_00719f6c;
extern unsigned char DAT_00719f70;
extern unsigned char DAT_00719f74;
extern char s_welcome_00719f58[];
int no_key_action(void);
int start_page_timer(unsigned int callback, unsigned int rate);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int edit_page_text_field(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int place_text_cursor(void);
int draw_developer_page(void);
int developer_page_action(void);
int blink_password_cursor(void);
int strcpy();

void show_developer_page(void)
{
    char this_keys[12];
    int count_9;
    int the_index;
    int this_saved1;
    int this_saved2;

    count_9 = 4;
    the_index = 0;
    this_keys[0] = '1';
    this_keys[1] = '2';
    this_keys[2] = '3';
    this_keys[3] = '4';
    this_keys[4] = '5';
    this_keys[5] = '6';
    this_keys[6] = '7';
    this_keys[7] = '8';
    this_keys[8] = '9';
    this_keys[9] = '0';
    this_keys[10] = '-';
    this_keys[11] = '=';
    open_page((void *)draw_developer_page, (void *)developer_page_action, (void *)no_key_action);
    if (page_choice_1 == 0) {
        DAT_00690a42 = 0;
        add_text_field(0x15e, 0x8c, 0x1d6, 0x9e, 0, 0x14, &page_text + 0x32, 8);
    }
    else if (page_choice_1 == 10) {
        for (count_9 = 0; count_9 < 0xe; count_9 = count_9 + 1) {
            add_hotspot(count_9, 100, count_9 * 0xf + 0x3c, 100, 0xf);
        }
    }
    else if (page_choice_1 == 0xb) {
        add_text_field(100, 0x8c, 200, 0x9e, 0, 0x14, &DAT_00719f48, 8);
        add_text_field(100, 0xaa, 200, 0xbc, 0, 0x14, &DAT_00719f4c, 0);
        add_text_field(100, 200, 200, 0xda, 0, 0x14, &DAT_00719f50, 0);
        add_text_field(100, 0xe6, 200, 0xf8, 0, 0x14, &DAT_00719f54, 0);
        strcpy(&page_text + 0x32, s_welcome_00719f58);
        strcpy(&page_text + 100, &DAT_00719f60);
        strcpy(&page_text + 150, &DAT_00719f64);
        strcpy(&page_text + 200, &DAT_00719f68);
        add_hotspot_key(0, 0x32, 0x104, 100, 0x14, 0x400d);
        add_hotspot_key(0, 0x32, 0x122, 100, 0x14, 0x61);
        add_text_field(0xa0, 0x122, 200, 0x134, 0, 0x14, &DAT_00719f6c, 0);
        strcpy(&page_text + (control_count - 1) * 5 * 10, &DAT_00719f70);
    }
    else {
        switch (page_choice_1) {
        case 2:
            count_9 = 9;
            break;
        case 3:
            count_9 = 0xb;
            break;
        case 4:
            count_9 = 6;
            break;
        }
        for (; 0 < count_9; count_9 = count_9 - 1) {
            add_hotspot(the_index, 200, the_index * 0x14 + 0x50, 300, 0x14);
            page_controls[the_index + 1].key = (int)this_keys[the_index];
            the_index = the_index + 1;
        }
        add_hotspot(the_index + 5, 0x1b8, 0x127, 0x82, 0x1e);
        page_controls[the_index + 1].key = 0x400d;
        start_page_timer((void *)blink_password_cursor, 3);
    }
    add_control(0x66, &DAT_00719f74, 0x235, 0x19d, 0, 0x401b, 0, 1, 0);
    add_drag_hotspot(100, 0x20a, 0x182, 0x2c, 0x23);
    add_drag_hotspot(0x65, 0, 0, 0x280, 0x1e0);
    show_page(0);
    if (page_choice_1 == 0) {
        this_saved1 = mouse_x;
        this_saved2 = mouse_y;
        mouse_x = text_field_right;
        mouse_y = text_field_bottom;
        ui_mode = 0xc;
        place_text_cursor();
        edit_page_text_field(1);
        mouse_x = this_saved1;
        mouse_y = this_saved2;
    }
}
