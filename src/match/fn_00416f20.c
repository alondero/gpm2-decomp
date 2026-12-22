// MATCH: exact
// Oracle function at virtual address 0x00416f20.

#include "driver.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern short player_team;
extern int page_subject;
extern char DAT_00715d08;
extern char DAT_00715d0c;
extern char DAT_00715d10;
extern char DAT_00715d18;
extern char DAT_00715d1c;
extern char DAT_00715d20;
extern char DAT_00715d24;
extern char DAT_00715d28;
extern char DAT_00715d2c;
extern char DAT_00715d30;
extern char DAT_00715d34;
extern int control_count;
extern char s_25000_00715d00[];
int no_key_action(void);
int ignore_key(void);
int FUN_00417310(int param_1, int param_2);
int draw_driver_offer_page(void);
int driver_offer_page_action(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void show_driver_offer_page(void)
{
    int iVar1;
    char local_9c [152];

    iVar1 = find_driver((int)player_team, page_choice_2) - 1;
    DAT_006b742c = 0xf4;
    unsaved_changes = 1;
    if (page_context == 10) {
        open_page(draw_driver_offer_page, driver_offer_page_action, no_key_action);
    }
    else {
        open_page(draw_driver_offer_page, driver_offer_page_action, ignore_key);
    }
    if (iVar1 < 0) {
        add_text_field(0x226, 0x104, 0x264, 0x114, 0, 8, s_25000_00715d00, 0x100);
        add_text_field(0x238, 0x11e, 0x264, 0x12e, 0, 2, &DAT_00715d08, 0x100);
        add_text_field(0x21b, 0x138, 0x264, 0x148, 0, 8, &DAT_00715d0c, 0x100);
        add_text_field(0x21b, 0x14c, 0x264, 0x15c, 0, 8, &DAT_00715d10, 0x100);
    }
    else {
        sprintf(local_9c, &DAT_00715d18, drivers[iVar1].salary);
        add_text_field(0x226, 0x104, 0x264, 0x114, 0, 8, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d1c, (unsigned int)drivers[iVar1].contract_races);
        add_text_field(0x238, 0x11e, 0x264, 0x12e, 0, 2, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d20, drivers[iVar1].race_bonus);
        add_text_field(0x21b, 0x138, 0x264, 0x148, 0, 8, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d24, drivers[iVar1].championship_bonus);
        add_text_field(0x21b, 0x14c, 0x264, 0x15c, 0, 8, local_9c, 0x100);
    }
    if (drivers[page_choice_1].pays_to_drive != 0) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(0, &DAT_00715d28, 0x4e, 0x61, 1, 0, 0, 0, 0x20);
    disable_control(control_count - 1);
    add_control(2, &DAT_00715d2c, 0x229, 0x195, 2, 0x401b, 0, 5, 0);
    if ((player_team == page_subject) && (page_choice_2 == 2)) {
        add_control(4, &DAT_00715d30, 0x1e3, 0x164, 2, 100, 0, 3, 0);
    }
    if (FUN_00417310((int)player_team, page_choice_1) != 0) {
        add_control(1, &DAT_00715d34, 0x1e3, 0x195, 2, 0x6f, 0, 7, 0);
    }
    page_choice_3 = page_choice_2;
    DAT_006ba6e4 = control_count;
    show_page(0);
}
