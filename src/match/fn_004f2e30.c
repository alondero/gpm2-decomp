// MATCH: exact
// Oracle function at virtual address 0x004f2e30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned int DAT_005b0220;
extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned char DAT_006be770;
extern unsigned char DAT_006bec30;
extern unsigned char text_buffer;
extern unsigned char DAT_006dfa50;
extern unsigned char DAT_006e8b30;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned char DAT_0071b2e8;
extern unsigned char DAT_0071b2ec;
extern unsigned char DAT_0071b2f0;
extern unsigned char DAT_0071b2f4;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int draw_supplier_offer_panel(void);
int supplier_offer_panel_action(void);
int sprintf();
int strcpy();

void show_supplier_offer_panel(unsigned int param_1)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        unsigned int local_3c;
        char local_38[52];
    } f;

    DAT_005b0220 = param_1;
    switch(DAT_005b0220) {
    case 1:
        LoadStringA(app_instance, 0x22eb, &text_buffer, 0xff);
        f.ii = (int)&text_buffer;
        strcpy(f.local_38, f.ii);
        f.local_3c = *(unsigned int *)(&DAT_006bec30 + page_choice_2 * 0x24);
        break;
    case 2:
        LoadStringA(app_instance, 0x22f8, &text_buffer, 0xff);
        f.vv = (int)&text_buffer;
        strcpy(f.local_38, f.vv);
        f.local_3c = *(unsigned int *)(&DAT_006e8b30 + page_choice_2 * 0x24);
        break;
    case 3:
        LoadStringA(app_instance, 0x3aaa, &text_buffer, 0xff);
        f.ff = (int)&text_buffer;
        strcpy(f.local_38, f.ff);
        f.local_3c = *(unsigned int *)(&DAT_006be770 + page_choice_2 * 0x24);
        break;
    case 4:
        LoadStringA(app_instance, 0x277e, &text_buffer, 0xff);
        f.ss = (int)&text_buffer;
        strcpy(f.local_38, f.ss);
        f.local_3c = *(unsigned int *)(&DAT_006dfa50 + page_choice_2 * 0x24);
        break;
    }
    open_panel(f.local_38, 0x140, 0x118, 0, draw_supplier_offer_panel, supplier_offer_panel_action);
    panel_x = 200;
    panel_y = 0x34;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    f.cc = (int)&text_buffer;
    add_panel_control(0, f.cc, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    f.cccc = (int)&text_buffer;
    add_panel_control(0, f.cccc, 0, 0, 2, 99, 2, 0, 0x5000);
    add_panel_control(0, &DAT_0071b2e8, 0x119, 0x78, 2, 99, 0, 0, 8);
    add_panel_control(0, &DAT_0071b2ec, 0x105, 0x78, 2, 99, 0, 0, 0x10);
    add_panel_text_field(0xd7, 0x78, 0x104, 0x8c, 0, 3, &DAT_0071b2f0, 0);
    sprintf(f.local_38, &DAT_0071b2f4, f.local_3c);
    add_panel_text_field(0xd7, 0xa0, 0x104, 0xb4, 0, 6, f.local_38, 0);
    show_panel(0);
}
