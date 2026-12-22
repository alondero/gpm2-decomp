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
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);
int sprintf();

void FUN_00453a20(void)
{
    struct {
        int i;
        unsigned int local_1c;
        char name[20];
    } f;

    for (f.i = 0; f.i < 8; f.i = f.i + 1) {
        sprintf(f.name, s_part_part_d_edy_007176e8, f.i + 0xb);
        if (page_context == 6) {
            f.local_1c = newest_part(page_choice_1, f.i + 0xb);
            f.local_1c = (unsigned int)teams[page_choice_1].part_owned[f.i + 11][f.local_1c];
        }
        else {
            f.local_1c = fitted_part(page_choice_1, page_choice_2, f.i + 0xb, 0, 2);
        }
        load_file_block(f.name, f.i * 0x14a0 + control_pictures, 0x14a0, f.local_1c);
    }
}
