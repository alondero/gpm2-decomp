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

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int network_players;
extern unsigned char text_buffer;
extern int app_instance;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int log_link_text(LPARAM text);
int memset();
int strchr();
int strcpy();
int strlen();

void send_player_list(void)
{
    int the_text;
    int i;

    char data_9[500];
    int local_1;
    char this_text[200];

    data_9[0] = 0;
    local_1 = 0;
    LoadStringA(app_instance, 0x3b93, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    log_link_text(the_text);
    for (i = 0; network_players > i; i = i + 1) {
        log_link_text(this_text);
        strcpy(strchr(data_9, 0) + 1, this_text);
        local_1 = strlen(this_text) + 1;
    }
    memset(this_text, 0x2d, 0xc6);
    log_link_text(this_text);
    send_packet(0x67, 0, 0xfe, 0, data_9, local_1);
}
