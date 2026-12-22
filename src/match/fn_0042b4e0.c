// MATCH: exact
// Oracle function at virtual address 0x0042b4e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char main_picture_file;
extern unsigned short main_picture_number;
extern unsigned char icon_bar_icons;
extern unsigned short game_options;
extern unsigned char stages_to_play;
extern unsigned char toolbar_is_old_style;
extern unsigned int advice_seen;
extern unsigned int advice_seen_2;
extern unsigned int advice_seen_3;
extern unsigned int advice_seen_4;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int load_menu_strip(void);
int load_icon_bar(void);
int place_main_buttons(int picture);
unsigned int load_mixer(void);
int load_car_pictures(void);
int strcpy();

void set_default_options(void)
{
    int i;
    unsigned int local_2c [10];

    i = 0;
    local_2c[0] = 0;
    local_2c[1] = 1;
    local_2c[2] = 2;
    local_2c[3] = 0xd;
    local_2c[4] = 0xe;
    local_2c[5] = 0xf;
    local_2c[6] = 0x1a;
    local_2c[7] = 0x1d;
    local_2c[8] = 0x23;
    local_2c[9] = 0x29;
    load_menu_strip();
    load_car_pictures();
    load_mixer();
    strcpy(&main_picture_file, "main3.pcx");
    main_picture_number = 0;
    game_options = 0;
    stages_to_play = 0x3f;
    game_options = game_options & 0xfff7;
    game_options = game_options | 1;
    game_options = game_options & 0xfffd;
    game_options = game_options | 0x100;
    advice_seen = 0xffffffff;
    advice_seen_2 = 0xffffffff;
    advice_seen_3 = 0xffffffff;
    advice_seen_4 = 0xffffffff;
    place_main_buttons(0);
    load_icon_bar();
    for (i = 0; i < 0xc; i = i + 1) {
        (&icon_bar_icons)[i] = 0xfa;
    }
    for (i = 0; i < 10; i = i + 1) {
        (&icon_bar_icons)[i] = *(unsigned char *)(local_2c + i);
    }
    toolbar_is_old_style = 1;
    load_file("scr_cfg.scg", &main_picture_file, 0x76);
}
