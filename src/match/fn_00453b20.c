// MATCH: exact
// Oracle function at virtual address 0x00453b20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f16c;
extern int control_pictures;
extern char s_part_part10_edy_00717708[];
extern char s_part_part_d_edy_007176f8[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * newest_part(int param_1, int param_2);
int sprintf();

void FUN_00453b20(void)
{
    struct {
        int loop;
        int value;
        char text[20];
    } f;
    for (f.loop = 0; f.loop < 8; f.loop = f.loop + 1) {
        sprintf(f.text, s_part_part_d_edy_007176f8, f.loop);
        if (page_context == 6) {
            f.value = (int)newest_part(page_choice_1, f.loop);
            f.value = (unsigned int)(unsigned char)*(&DAT_0069f16c + (page_choice_1 * 0xe78) * 1 + f.loop * 0x10 + f.value);
        }
        else {
            f.value = fitted_part(page_choice_1, page_choice_2, f.loop, 0, 2);
        }
        load_file_block(f.text, f.loop * 0x14a0 + control_pictures, 0x14a0, f.value);
    }
    load_file_block(s_part_part10_edy_00717708, control_pictures + 0xa500, 0x14a0, fitted_part(page_choice_1, page_choice_2, 10, 0, 2));
}
