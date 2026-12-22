// MATCH: exact
// Oracle function at virtual address 0x0044c1a0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memset
#undef strchr
#undef strcpy
#undef strlen

extern int network_players;
extern unsigned char text_buffer;
extern int app_instance;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int FUN_00509ad0(LPARAM lparam);
int memset();
int strchr();
int strcpy();
int strlen();

void FUN_0044c1a0(void)
{
    int the_text;
    int i;

    struct frame {
        char data [500];
        int local_d0;
        char text [200];
    } pp;

    pp.data[0] = 0;
    pp.local_d0 = 0;
    LoadStringA(app_instance, 0x3b93, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    FUN_00509ad0(the_text);
    for (i = 0; (&network_players)[0] > i; i = i + 1) {
        FUN_00509ad0(pp.text);
        strcpy(strchr(pp.data, 0) + 1, pp.text);
        pp.local_d0 = strlen(pp.text) + 1;
    }
    memset(pp.text, 0x2d, 0xc6);
    FUN_00509ad0(pp.text);
    send_packet(0x67, 0, 0xfe, 0, pp.data, pp.local_d0);
}
