// MATCH: exact
// Oracle function at virtual address 0x0047e770.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern char s_sponbutt_edy_007186c0[];
extern char s_sponpics_edy_007186d0[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int sort_sponsors(void);

void load_sponsor_buttons(void)
{
    sort_sponsors();
    page_choice_1 = 0;
    control_pictures = page_button_pictures;
    load_file(s_sponbutt_edy_007186c0, control_pictures, 0xa500);
    load_file(s_sponpics_edy_007186d0, control_pictures + 0xa500, 0x300);
}
