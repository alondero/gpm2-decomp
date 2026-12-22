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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int draw_copy_plans_panel(void);
int copy_plans_panel_action(void);
int strcat();
int strcpy();

void show_copy_plans_panel(void)
{
    struct {
        char *slot12;
        char *slot11;
        char *slot10;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int unused;
        int mode;
        char local_a0[52];
        char local_6c[52];
        char local_38[52];
    } frame;

    frame.unused = 0;
    frame.mode = page_choice_2;
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    frame.slot0 = &text_buffer;
    strcpy(frame.local_38, frame.slot0);
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    frame.slot1 = &text_buffer;
    strcpy(frame.local_6c, frame.slot1);
    LoadStringA(app_instance, 0x1af4, &text_buffer, 0xff);
    frame.slot2 = &text_buffer;
    strcpy(frame.local_a0, frame.slot2);
    if (page_context == 6) {
        frame.mode = 2;
    }
    switch (frame.mode) {
    case 0:
        LoadStringA(app_instance, 0x1af5, &text_buffer, 0xff);
        frame.slot3 = &text_buffer;
        strcat(frame.local_38, frame.slot3);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        frame.slot4 = &text_buffer;
        strcat(frame.local_6c, frame.slot4);
        break;
    case 1:
        LoadStringA(app_instance, 0x1af7, &text_buffer, 0xff);
        frame.slot5 = &text_buffer;
        strcat(frame.local_38, frame.slot5);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        frame.slot6 = &text_buffer;
        strcat(frame.local_6c, frame.slot6);
        break;
    case 2:
        LoadStringA(app_instance, 0x1af7, &text_buffer, 0xff);
        frame.slot7 = &text_buffer;
        strcat(frame.local_38, frame.slot7);
        LoadStringA(app_instance, 0x1af5, &text_buffer, 0xff);
        frame.slot8 = &text_buffer;
        strcat(frame.local_6c, frame.slot8);
        LoadStringA(app_instance, 0x1af6, &text_buffer, 0xff);
        frame.slot9 = &text_buffer;
        strcat(frame.local_a0, frame.slot9);
        break;
    }
    LoadStringA(app_instance, 0x1af8, &text_buffer, 0xff);
    frame.slot10 = &text_buffer;
    open_panel(frame.slot10, 0xe1, 0x100, 0, draw_copy_plans_panel, copy_plans_panel_action);
    LoadStringA(app_instance, 0x11de, &text_buffer, 0xff);
    frame.slot11 = &text_buffer;
    add_panel_control(0, frame.slot11, 0, 0, 2, 99, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1af9, &text_buffer, 0xff);
    frame.slot12 = &text_buffer;
    add_panel_control(0, frame.slot12, 0, 0x28, 5, 0x31, 0, 0, 0x200);
    add_panel_control(0, frame.local_38, 0, 0x50, 5, 0x32, 0, 0, 0x200);
    add_panel_control(0, frame.local_6c, 0, 0x78, 5, 0x33, 0, 0, 0x200);
    if (page_context == 6) {
        add_panel_control(0, frame.local_a0, 0, 0xa0, 5, 0x34, 0, 0, 0x200);
    }
    show_panel(0);
}
