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
#pragma pack(push, 1)
    struct {
        unsigned char local_28;
        char pad_1[3];
        unsigned char local_24;
        char pad_2[3];
        unsigned char local_20;
        char pad_3[3];
        unsigned char local_1c;
        char pad_4[3];
        char local_18;
        char local_17;
        char local_16;
        char local_15;
        char local_14;
        char local_13;
        char local_12;
        char local_11;
        char local_10;
        char local_f;
        char local_e;
        char local_d;
        char local_c;
        char local_b;
        char local_a;
        char local_9;
        char local_8;
        char local_7;
        char local_6;
        char local_5;
        char local_4;
        char local_3;
        char local_2;
        char local_1;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0;
    _f.local_17 = 1;
    _f.local_16 = 2;
    _f.local_15 = 3;
    _f.local_14 = 4;
    _f.local_13 = 7;
    _f.local_12 = 5;
    _f.local_11 = 6;
    _f.local_10 = 7;
    _f.local_f = 8;
    _f.local_e = 9;
    _f.local_d = 7;
    _f.local_c = 7;
    _f.local_b = 9;
    _f.local_a = 8;
    _f.local_9 = 7;
    _f.local_8 = 6;
    _f.local_7 = 7;
    _f.local_6 = 4;
    _f.local_5 = 3;
    _f.local_4 = 2;
    _f.local_3 = 1;
    _f.local_2 = 0;
    _f.local_1 = 0xff;
    restore_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    draw_picture((unsigned char)walking_figure_picture, walking_figure_x, 0x1a0, 0x18, 0x18, page_button_pictures + 0x6720);
    show_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    switch (walking_figure_state) {
    case 0:
        walking_figure_x = walking_figure_x + 3;
        if (walking_figure_x >= 0x1da) {
            walking_figure_state = 1;
        }
        _f.local_1c = walking_figure_picture;
        walking_figure_picture++;
        if (_f.local_1c == 5) {
            walking_figure_picture = 0;
        }
        return;
    case 1:
        _f.local_20 = walking_figure_picture;
        walking_figure_picture++;
        if (_f.local_20 == 0xc) {
            walking_figure_state = 2;
        }
        return;
    case 2:
        walking_figure_x = walking_figure_x - 3;
        if (walking_figure_x <= 0x127) {
            walking_figure_state = 3;
        }
        _f.local_24 = walking_figure_picture;
        walking_figure_picture++;
        if (_f.local_24 == 0x11) {
            walking_figure_picture = 0xd;
        }
        return;
    case 3:
        _f.local_28 = walking_figure_picture;
        walking_figure_picture++;
        if (_f.local_28 == 0x18) {
            walking_figure_state = 0;
            walking_figure_picture = 0;
        }
        return;
    }
}
