// MATCH: exact
// Oracle function at virtual address 0x00458c60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int graphics_buffer;
extern int DAT_006f7378;
extern char s_colflags_edy_007178fc[];
extern char s_engine_edy_00717924[];
extern char s_extext_edy_00717918[];
extern char s_general_edy_00717930[];
extern char s_lrgdaid_edy_007178f0[];
extern char s_plusneg_edy_0071790c[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00458d90(void);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_00458c60(void)
{
    control_pictures = page_button_pictures;
    load_file(s_lrgdaid_edy_007178f0, page_button_pictures, 0xce40);
    load_file(s_colflags_edy_007178fc, graphics_buffer + 15000, 0x1b80);
    load_file(s_plusneg_edy_0071790c, DAT_006f7378 + 0x9060, 0x300);
    load_file(s_extext_edy_00717918, DAT_006f7378 + 0x3de0, 0x2940);
    if (DAT_00645d02 == 6) {
        load_file(s_engine_edy_00717924, DAT_006f7378 + 0x5280, 0x2940);
        load_file_block(s_general_edy_00717930, DAT_006f7378 + 0x5280, 0x14a0, 4);
    }
    if (DAT_00645d02 == 5) {
        page_choice_2 = FUN_0050bbd0(page_choice_1, page_choice_2);
    }
    else if (DAT_00645d02 == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    FUN_00458d90();
}
