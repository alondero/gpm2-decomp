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
int draw_term_values(void);
int draw_staff_page(void);
int staff_page_action(void);
int find_salary_ranges(void);
int keep_or_restore_assistants(unsigned int role, int person, int restore);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_staff_page(void)
{
    int i;
    char text [152];

    i = 0;
    find_salary_ranges();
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
    keep_or_restore_assistants((int)staff_kind, page_subject, 1);
    open_page(draw_staff_page, staff_page_action, ignore_key);
    for (; i < 5; i = i + 1) {
        switch(staff_kind) {
        case 4:
            sprintf(text, &DAT_00715d84,
                *(unsigned int *)(&DAT_006b3d56 + (4 - i) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, i * 0x14 + 0x110, 0x11b, i * 0x14 + 0x11e,
                i * 0x14 + 0x112, 6, text, 0x80);
            break;
        case 5:
            sprintf(text, &DAT_00715d88,
                *(unsigned int *)(&DAT_006ac506 + (4 - i) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, i * 0x14 + 0x110, 0x11b, i * 0x14 + 0x11e,
                i * 0x14 + 0x112, 6, text, 0x80);
            break;
        case 6:
            sprintf(text, &DAT_00715d8c,
                *(unsigned int *)(&DAT_006ad176 + (4 - i) * 4 + page_subject * 0x4c));
            add_text_field(0xe1, i * 0x14 + 0x110, 0x11b, i * 0x14 + 0x11e,
                i * 0x14 + 0x112, 6, text, 0x80);
            break;
        case 7:
            sprintf(text, &DAT_00715d90,
                *(unsigned int *)(&DAT_0069d268 + (4 - i) * 4 + page_subject * 0x4e));
            add_text_field(0xe1, i * 0x14 + 0x110, 0x11b, i * 0x14 + 0x11e,
                i * 0x14 + 0x112, 6, text, 0x80);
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
    page_after_draw = draw_term_values;
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
