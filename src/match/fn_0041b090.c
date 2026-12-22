// MATCH: exact
// Oracle function at virtual address 0x0041b090.

extern short page_context;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int page_after_draw;
extern short player_team;
extern int page_subject;
extern char staff_kind;
extern char DAT_00715d84;
extern char DAT_00715d88;
extern char DAT_00715d8c;
extern char DAT_00715d90;
extern char DAT_00715d94;
extern char DAT_00715d98;
extern char DAT_00715d9c;
extern char DAT_00715da0;
extern char DAT_00715da4;
extern char DAT_00715da8;
extern char DAT_00715dac;
extern char DAT_00715db0;
extern char DAT_00715db4;
extern char DAT_00715db8;
extern char DAT_00715dbc;
extern char DAT_00715dc0;
extern char DAT_00715dc4;
extern int control_count;
int ignore_key(void);
int FUN_0041b640(void);
int draw_staff_page(void);
int staff_page_action(void);
int FUN_0041e2a0(void);
int FUN_0041e790(unsigned int param_1, int param_2, int param_3);
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int find_commercial_manager(int param_1);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int add_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void show_staff_page(void)
{
    int local_a0;
    char local_9c [152];

    local_a0 = 0;
    FUN_0041e2a0();
    switch(staff_kind) {
    case 4:
        page_subject = find_designer((int)player_team);
        break;
    case 5:
        page_subject = find_engineer((int)player_team);
        break;
    case 6:
        page_subject = find_mechanic((int)player_team);
        break;
    case 7:
        page_subject = find_commercial_manager((int)player_team);
        break;
    }
    FUN_0041e790((int)staff_kind, page_subject, 1);
    open_page(draw_staff_page, staff_page_action, ignore_key);
    for (; local_a0 < 5; local_a0 = local_a0 + 1) {
        switch(staff_kind) {
        case 4:
            sprintf(local_9c, &DAT_00715d84,
                *(unsigned int *)(&DAT_006b3d56 + (4 - local_a0) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 5:
            sprintf(local_9c, &DAT_00715d88,
                *(unsigned int *)(&DAT_006ac506 + (4 - local_a0) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 6:
            sprintf(local_9c, &DAT_00715d8c,
                *(unsigned int *)(&DAT_006ad176 + (4 - local_a0) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 7:
            sprintf(local_9c, &DAT_00715d90,
                *(unsigned int *)(&DAT_0069d268 + (4 - local_a0) * 4 + page_subject * 0x4e));
            add_text_field(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        }
        disable_control(control_count - 1);
    }
    add_control(0, &DAT_00715d94, 0xb3, 0x10e, 1, 0, 0, 0, 8);
    add_control(0, &DAT_00715d98, 0xb3, 0x122, 1, 0, 0, 0, 8);
    add_control(0, &DAT_00715d9c, 0xb3, 0x136, 1, 0, 0, 0, 8);
    add_control(0, &DAT_00715da0, 0xb3, 0x14a, 1, 0, 0, 0, 8);
    add_control(0, &DAT_00715da4, 0xb3, 0x15e, 1, 0, 0, 0, 8);
    add_control(0, &DAT_00715da8, 0x6b, 0x10e, 1, 0, 0, 0, 0x10);
    add_control(0, &DAT_00715dac, 0x6b, 0x122, 1, 0, 0, 0, 0x10);
    add_control(0, &DAT_00715db0, 0x6b, 0x136, 1, 0, 0, 0, 0x10);
    add_control(0, &DAT_00715db4, 0x6b, 0x14a, 1, 0, 0, 0, 0x10);
    add_control(0, &DAT_00715db8, 0x6b, 0x15e, 1, 0, 0, 0, 0x10);
    add_control(0, &DAT_00715dbc, 0x23a, 0x199, 2, 0x400d, 0, 5, 0);
    add_control(0, &DAT_00715dc0, 0x23a, 0x167, 2, 0x401b, 0, 9, 0);
    add_control(0, &DAT_00715dc4, 0xe6, 100, 2, 0, 1, 7, 0);
    page_after_draw = FUN_0041b640;
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
