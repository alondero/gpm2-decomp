// MATCH: exact
// Oracle function at virtual address 0x0047e0e0.

extern int page_button_pictures;
extern unsigned short walking_figure_x;
extern char walking_figure_state;
extern char walking_figure_picture;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void walking_figure_step(void)
{
    struct {
        char local_14;
        char local_13;
        char local_12;
        char local_11;
    } this_record;
    struct {
        char local_8;
        char local_7;
        char local_6;
        char local_5;
    } the_record;
    struct {
        char local_c;
        char local_b;
        char local_a;
        char local_9;
    } record_2;
    unsigned char local_4;
    struct {
        char local_10;
        char local_f;
        char local_e;
        char local_d;
    } record_3;
    struct {
        char local_18;
        char local_17;
        char local_16;
        char local_15;
    } record_4;
    unsigned char local_5;
    unsigned char local_7;
    unsigned char local_6;
    struct {
        char local_4;
        char local_3;
        char local_2;
        char local_1;
    } record_8;

    record_4.local_18 = 0;
    record_4.local_17 = 1;
    record_4.local_16 = 2;
    record_4.local_15 = 3;
    this_record.local_14 = 4;
    this_record.local_13 = 7;
    this_record.local_12 = 5;
    this_record.local_11 = 6;
    record_3.local_10 = 7;
    record_3.local_f = 8;
    record_3.local_e = 9;
    record_3.local_d = 7;
    record_2.local_c = 7;
    record_2.local_b = 9;
    record_2.local_a = 8;
    record_2.local_9 = 7;
    the_record.local_8 = 6;
    the_record.local_7 = 7;
    the_record.local_6 = 4;
    the_record.local_5 = 3;
    record_8.local_4 = 2;
    record_8.local_3 = 1;
    record_8.local_2 = 0;
    record_8.local_1 = 0xff;
    restore_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    draw_picture((unsigned char)walking_figure_picture, walking_figure_x, 0x1a0, 0x18, 0x18, page_button_pictures + 0x6720);
    show_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    switch (walking_figure_state) {
    case 0:
        walking_figure_x = walking_figure_x + 3;
        if (walking_figure_x >= 0x1da) {
            walking_figure_state = 1;
        }
        local_4 = walking_figure_picture;
        walking_figure_picture++;
        if (local_4 == 5) {
            walking_figure_picture = 0;
        }
        return;
    case 1:
        local_5 = walking_figure_picture;
        walking_figure_picture++;
        if (local_5 == 0xc) {
            walking_figure_state = 2;
        }
        return;
    case 2:
        walking_figure_x = walking_figure_x - 3;
        if (walking_figure_x <= 0x127) {
            walking_figure_state = 3;
        }
        local_6 = walking_figure_picture;
        walking_figure_picture++;
        if (local_6 == 0x11) {
            walking_figure_picture = 0xd;
        }
        return;
    case 3:
        local_7 = walking_figure_picture;
        walking_figure_picture++;
        if (local_7 == 0x18) {
            walking_figure_state = 0;
            walking_figure_picture = 0;
        }
        return;
    }
}
