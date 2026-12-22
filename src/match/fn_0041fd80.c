// MATCH: exact
// Oracle function at virtual address 0x0041fd80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"

extern char unsaved_changes;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern int control_pictures;
extern int page_subject;
extern int page_button_pictures;
extern char staff_kind;
extern char DAT_00715e10;
extern char DAT_00715e14;
extern char DAT_00715e18;
extern char DAT_00715e1c;
extern char DAT_00715e20;
extern char DAT_00715e24;
extern char DAT_00715e28;
extern char DAT_00715e2c;
extern char DAT_00715e30;
extern char DAT_00715e34;
extern char DAT_00715e38;
extern char DAT_00715e3c;
extern char DAT_00715e40;
extern char DAT_00715e44;
extern char DAT_00715e48;
extern char DAT_00715e4c;
extern char DAT_00715e50;
extern int control_count;
extern char s_persbutt_edy_00715e00[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int draw_staff_offer_page(void);
int staff_offer_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void show_staff_offer_page(void)
{
    char local_88 [132];

    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715e00, control_pictures, 0x5280);
    unsaved_changes = 1;
    DAT_006b742c = 0xf4;
    open_page(draw_staff_offer_page, staff_offer_page_action, ignore_key);
    add_control(0, &DAT_00715e10, 0x21f, 0x195, 2, 0x400d, 1, 5, 0);
    switch(staff_kind) {
    case 4:
        sprintf(local_88, &DAT_00715e14, designers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e18, designers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e1c, designers[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e20, designers[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 5:
        sprintf(local_88, &DAT_00715e24, engineers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e28, engineers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e2c, engineers[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e30, engineers[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 6:
        sprintf(local_88, &DAT_00715e34, mechanics[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e38, mechanics[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e3c, mechanics[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e40, mechanics[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 7:
        sprintf(local_88, &DAT_00715e44, commercial_managers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e48, commercial_managers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e4c, (unsigned int)commercial_managers[page_subject].commission);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 2, local_88, 0x100);
        add_hotspot(0, 0xd7, 0xb2, 1, 1);
        break;
    }
    add_control(0, &DAT_00715e50, 0x1d9, 0x195, 2, 0, 1, 7, 0);
    DAT_006ba6e4 = control_count;
    show_page(0);
}
