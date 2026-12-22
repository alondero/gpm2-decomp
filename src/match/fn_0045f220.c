// MATCH: exact
// Oracle function at virtual address 0x0045f220.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern short page_context;
extern int page_choice_2;
extern char text_buffer;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_copy_plans_panel(void);
int copy_plans_panel_action(void);
int strcat();
int strcpy();

void show_copy_plans_panel(void)
{
    char *slot12_6;
    char *the_slot11;
    char *the_slot10;
    char *this_slot9;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int unused_3;
    int the_mode;
    char the_label[52];
    char label_4[52];
    char label_3[52];

    unused_3 = 0;
    the_mode = page_choice_2;
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    strcpy(label_3, slot0_2);
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    strcpy(label_4, slot1_2);
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    strcpy(the_label, slot2_2);
    if (page_context == 6) {
        the_mode = 2;
    }
    switch (the_mode) {
    case 0:
        LoadStringA(app_instance, 0x1af5, &text_buffer, 0xff);
        slot3_2 = &text_buffer;
        strcat(label_3, slot3_2);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        slot4_2 = &text_buffer;
        strcat(label_4, slot4_2);
        break;
    case 1:
        LoadStringA(app_instance, 0x1af7, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        strcat(label_3, slot5_2);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        slot6_2 = &text_buffer;
        strcat(label_4, slot6_2);
        break;
    case 2:
        LoadStringA(app_instance, 0x1af7, &text_buffer, 0xff);
        slot7_2 = &text_buffer;
        strcat(label_3, slot7_2);
        LoadStringA(app_instance, 0x1af5, &text_buffer, 0xff);
        this_slot8 = &text_buffer;
        strcat(label_4, this_slot8);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        this_slot9 = &text_buffer;
        strcat(the_label, this_slot9);
        break;
    }
    LoadStringA(app_instance, 0x1af8, &text_buffer, 0xff);
    the_slot10 = &text_buffer;
    open_panel(the_slot10, 0xe1, 0x100, 0, draw_copy_plans_panel, copy_plans_panel_action);
    LoadStringA(app_instance, 0x11de, &text_buffer, 0xff);
    the_slot11 = &text_buffer;
    add_panel_control(0, the_slot11, 0, 0, 2, 99, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1af9, &text_buffer, 0xff);
    slot12_6 = &text_buffer;
    add_panel_control(0, slot12_6, 0, 0x28, 5, 0x31, 0, 0, 0x200);
    add_panel_control(0, label_3, 0, 0x50, 5, 0x32, 0, 0, 0x200);
    add_panel_control(0, label_4, 0, 0x78, 5, 0x33, 0, 0, 0x200);
    if (page_context == 6) {
        add_panel_control(0, the_label, 0, 0xa0, 5, 0x34, 0, 0, 0x200);
    }
    show_panel(0);
}
