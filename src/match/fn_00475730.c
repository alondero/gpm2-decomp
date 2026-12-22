// MATCH: exact
// Oracle function at virtual address 0x00475730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
extern char s_des_ad_edy_00717dfc[];
extern char s_flasks_edy_00717e08[];
extern char s_general_edy_00717de0[];
extern char s_mecheads_edy_00717dec[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);

void load_research_pictures(void)
{
    control_pictures = page_button_pictures;
    load_file(s_general_edy_00717de0, page_button_pictures, 0x9060);
    load_file(s_mecheads_edy_00717dec, page_button_pictures + 0x9060, 0x3de0);
    load_file(s_des_ad_edy_00717dfc, page_button_pictures + 0xce40, 0x14a0);
    load_file(s_flasks_edy_00717e08, graphics_buffer, 0xa00);
}
