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

void load_external_part_pictures(void)
{
    char this_name[20];
    int i;
    unsigned int local_1;

    for (i = 0; i < 8; i = i + 1) {
        sprintf(this_name, s_part_part_d_edy_007176e8, i + 0xb);
        if (page_context == 6) {
            local_1 = newest_part(page_choice_1, i + 0xb);
            local_1 = (unsigned int)teams[page_choice_1].part_owned[i + 11][local_1];
        }
        else {
            local_1 = fitted_part(page_choice_1, page_choice_2, i + 0xb, 0, 2);
        }
        load_file_block(this_name, i * 0x14a0 + control_pictures, 0x14a0, local_1);
    }
}
