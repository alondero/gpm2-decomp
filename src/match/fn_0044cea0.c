// MATCH: exact
// Oracle function at virtual address 0x0044cea0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int network_players;
extern unsigned char link_players;
extern unsigned char DAT_00589f21;
extern unsigned int DAT_0069c8c0;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s__s__s__s_00717518[];
int sprintf();

void FUN_0044cea0(void)
{
    char *the_text;
    HWND handle;
    int h;
    int mm;
    char lparam_2[200];

    handle = DAT_0069c8c0;
    SendMessageA(GetDlgItem(handle, 0x3f4), 0x184, 0, 0);
    for (h = 1; (&network_players)[0] > h; h = h + 1) {
        LoadStringA(app_instance, 0x3e95, &text_buffer, 0xff);
        the_text = &text_buffer;
        sprintf(lparam_2, s__s__s__s_00717518, &link_players + h * 0x22 + 4, the_text,
            &team_names +
            (unsigned int)teams[(unsigned int)(unsigned char)(&DAT_00589f21)[h * 0x22]].name * 0x14
            );
        mm = SendDlgItemMessageA(handle, 0x3f4, 0x180, 0, (LPARAM)lparam_2);
    }
}
