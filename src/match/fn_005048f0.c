// MATCH: exact
// Oracle function at virtual address 0x005048f0.

#define WIN32_LEAN_AND_MEAN
#define calloc calloc_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef calloc
#undef strcpy

extern unsigned char link_choice;
extern int DAT_0054e6c4;
extern unsigned char DAT_0055d430;
extern int link_window;
extern int link_instance;
extern int link_app;
extern int link_title;
extern int network_players;
extern int network_mode;
extern int link_event_handler;
extern int link_packet_handler;
extern int link_extra_handler;
extern int main_window;
extern unsigned char DAT_0071ba00;
extern int _DAT_0054e6c8;
extern int _DAT_0054e6d0;
extern int _DAT_0054e6d4;
extern int _DAT_0054e6d8;
int read_link_settings(int *settings);
int register_chat_classes(HINSTANCE instance);
int calloc();
int strcpy();

int start_link(unsigned int instance, unsigned int handle, unsigned int param_3)
{
    unsigned int *puVar1;
    int result;
    int n;

    result = 0;
    network_players = 0;
    network_mode = 0;
    link_window = handle;
    link_instance = instance;
    link_packet_handler = 0;
    link_event_handler = 0;
    link_extra_handler = 0;
    link_title = param_3;
    puVar1 = calloc(1, 0x8a6);
    if (puVar1 == (unsigned int *)0x0) {
        return 0;
    }
    else {
        link_app = puVar1;
    }
    *puVar1 = 0;
    *(unsigned int *)((int)puVar1 + 0x7d6) = 0;
    *(unsigned short *)(puVar1 + 0x1fe) = 0;
    *(unsigned int *)((int)puVar1 + 0x7de) = 0;
    *(unsigned int *)((int)puVar1 + 0x7e6) = 1;
    *(unsigned char *)(puVar1 + 1) = 0;
    *(unsigned short *)((int)puVar1 + 0x7f6) = 0x4b00;
    *(unsigned char *)((int)puVar1 + 0x7f2) = 8;
    *(unsigned char *)((int)puVar1 + 0x7f3) = 2;
    *(unsigned char *)(puVar1 + 0x1fd) = 0x4e;
    *(unsigned char *)((int)puVar1 + 0x7f5) = 1;
    *(unsigned int *)((int)puVar1 + 0x7da) = 0;
    *(unsigned int *)((int)puVar1 + 0x83e) = 0;
    *(unsigned int *)((int)puVar1 + 0x842) = 0;
    *(unsigned int *)((int)puVar1 + 0x846) = 0;
    *(unsigned int *)((int)puVar1 + 0x84a) = 0;
    *(unsigned int *)((int)puVar1 + 0x84e) = 0;
    *(unsigned int *)((int)puVar1 + 0x852) = 0;
    *(unsigned int *)((int)puVar1 + 0x856) = 0;
    *(unsigned int *)((int)puVar1 + 0x85a) = 0;
    *(unsigned int *)((int)puVar1 + 0x7fa) = 0;
    *(unsigned int *)((int)puVar1 + 0x83a) = 0xffffff;
    *(unsigned int *)((int)puVar1 + 0x7ea) = 1;
    *(unsigned int *)((int)puVar1 + 0x7ee) = 1;
    *(unsigned int *)((int)puVar1 + 0x876) = main_window;
    *(HANDLE *)((int)puVar1 + 0x86a) = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 1, (LPCSTR)0x0);
    if (*(int *)((int)puVar1 + 0x86a) == 0) {
        CloseHandle(*(HANDLE *)((int)puVar1 + 0x8a2));
        CloseHandle(*(HANDLE *)((int)puVar1 + 0x88e));
        return 0;
    }
    DAT_0054e6c4 = 1;
    _DAT_0054e6c8 = 0x4b00;
    _DAT_0054e6d0 = 0x4e;
    _DAT_0054e6d4 = 8;
    _DAT_0054e6d8 = 1;
    strcpy(&(&link_choice)[0x20], &DAT_0071ba00);
    read_link_settings(&link_choice);
    for (n = 0; n < 5; n = n + 1) {
        *(unsigned int *)(&DAT_0055d430 + n * 0x32) = 0;
    }
    if (register_chat_classes(instance) != 0) {
        result = 1;
    }
    return result;
}
