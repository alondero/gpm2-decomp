// MATCH: exact
// Oracle function at virtual address 0x0042b4e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char main_picture_file;
extern unsigned short DAT_006b470e;
extern unsigned char icon_bar_icons;
extern unsigned short game_options;
extern unsigned char stages_to_play;
extern unsigned char DAT_006b4757;
extern unsigned int _DAT_00716122;
extern unsigned int _DAT_00716126;
extern unsigned int _DAT_0071612a;
extern unsigned int _DAT_0071612e;
extern char s_main3_pcx_007162d0[];
extern char s_scr_cfg_scg_007162dc[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int FUN_00411cd0(void);
int load_icon_bar(void);
int FUN_00445380(int param_1);
unsigned int FUN_004b3460(void);
int FUN_00518b30(void);
int strcpy();

void FUN_0042b4e0(void)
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
    FUN_00411cd0();
    FUN_00518b30();
    FUN_004b3460();
    strcpy(&main_picture_file, s_main3_pcx_007162d0);
    DAT_006b470e = 0;
    game_options = 0;
    stages_to_play = 0x3f;
    game_options = game_options & 0xfff7;
    game_options = game_options | 1;
    game_options = game_options & 0xfffd;
    game_options = game_options | 0x100;
    _DAT_00716122 = 0xffffffff;
    _DAT_00716126 = 0xffffffff;
    _DAT_0071612a = 0xffffffff;
    _DAT_0071612e = 0xffffffff;
    FUN_00445380(0);
    load_icon_bar();
    for (i = 0; i < 0xc; i = i + 1) {
        (&icon_bar_icons)[i] = 0xfa;
    }
    for (i = 0; i < 10; i = i + 1) {
        (&icon_bar_icons)[i] = *(unsigned char *)(local_2c + i);
    }
    DAT_006b4757 = 1;
    load_file(s_scr_cfg_scg_007162dc, &main_picture_file, 0x76);
}
