// MATCH: exact
// Oracle function at virtual address 0x004d71d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
extern unsigned char DAT_00705cf0;
extern char s_general_edy_0071a814[];
extern char s_handfont_edy_0071a804[];
extern char s_resulcar_edy_0071a820[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_004d7290(void);
int FUN_004de950(void);
int FUN_004df7b0(void);
int FUN_004e3460(void);

void FUN_004d71d0(unsigned int param_1)
{
    control_pictures = page_button_pictures;
    load_file(s_handfont_edy_0071a804, &DAT_00705cf0, 0xe000);
    load_file(s_general_edy_0071a814, control_pictures, 0xb9a0);
    load_file(s_resulcar_edy_0071a820, graphics_buffer, 0xd4f8);
    switch(param_1) {
    case 0:
        FUN_004e3460();
        break;
    case 1:
        FUN_004df7b0();
        break;
    case 2:
        FUN_004de950();
        break;
    case 3:
        FUN_004d7290();
        break;
    }
}
