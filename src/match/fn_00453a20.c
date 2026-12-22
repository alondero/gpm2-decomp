// MATCH: exact
// Oracle function at virtual address 0x00453a20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern char s_part_part_d_edy_007176e8[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * newest_part(int param_1, int param_2);
int sprintf();

void FUN_00453a20(void)
{
    struct {
        int local_20;
        unsigned int local_1c;
        char local_18[20];
    } f;

    for (f.local_20 = 0; f.local_20 < 8; f.local_20 = f.local_20 + 1) {
        sprintf(f.local_18, s_part_part_d_edy_007176e8, f.local_20 + 0xb);
        if (page_context == 6) {
            f.local_1c = newest_part(page_choice_1, f.local_20 + 0xb);
            f.local_1c = (unsigned int)teams[page_choice_1].part_owned[f.local_20 + 11][f.local_1c];
        }
        else {
            f.local_1c = fitted_part(page_choice_1, page_choice_2, f.local_20 + 0xb, 0, 2);
        }
        load_file_block(f.local_18, f.local_20 * 0x14a0 + control_pictures, 0x14a0, f.local_1c);
    }
}
