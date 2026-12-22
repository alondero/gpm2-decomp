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
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);
int sprintf();

void load_internal_part_pictures(void)
{
    int value_4;
    char this_text[20];
    int this_loop;
    for (this_loop = 0; this_loop < 8; this_loop = this_loop + 1) {
        sprintf(this_text, s_part_part_d_edy_007176f8, this_loop);
        if (page_context == 6) {
            value_4 = (int)newest_part(page_choice_1, this_loop);
            value_4 = (unsigned int)(unsigned char)*(&DAT_0069f16c + (page_choice_1 * 0xe78) * 1 + this_loop * 0x10 + value_4);
        }
        else {
            value_4 = fitted_part(page_choice_1, page_choice_2, this_loop, 0, 2);
        }
        load_file_block(this_text, this_loop * 0x14a0 + control_pictures, 0x14a0, value_4);
    }
    load_file_block(s_part_part10_edy_00717708, control_pictures + 0xa500, 0x14a0, fitted_part(page_choice_1, page_choice_2, 10, 0, 2));
}
