// MATCH: exact
// Oracle function at virtual address 0x005048f0.

#define WIN32_LEAN_AND_MEAN
#define calloc calloc_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef calloc
#undef strcpy

extern unsigned char link_choice;
extern int serial_port_choice;
extern unsigned char kept_packet_is_used;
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
extern int serial_speed;
extern int serial_parity;
extern int serial_data_bits;
extern int serial_stop_bits;
int read_link_settings(int *settings);
int register_chat_classes(HINSTANCE instance);
int calloc();
int strcpy();

int start_link(unsigned int instance, unsigned int handle, unsigned int title)
{
    unsigned int *new_link;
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
    link_title = title;
    new_link = calloc(1, 0x8a6);
    if (new_link == (unsigned int *)0x0) {
        return 0;
    }
    else {
        link_app = new_link;
    }
    *new_link = 0;
    *(unsigned int *)((int)new_link + 0x7d6) = 0;
    *(unsigned short *)(new_link + 0x1fe) = 0;
    *(unsigned int *)((int)new_link + 0x7de) = 0;
    *(unsigned int *)((int)new_link + 0x7e6) = 1;
    *(unsigned char *)(new_link + 1) = 0;
    *(unsigned short *)((int)new_link + 0x7f6) = 0x4b00;
    *(unsigned char *)((int)new_link + 0x7f2) = 8;
    *(unsigned char *)((int)new_link + 0x7f3) = 2;
    *(unsigned char *)(new_link + 0x1fd) = 0x4e;
    *(unsigned char *)((int)new_link + 0x7f5) = 1;
    *(unsigned int *)((int)new_link + 0x7da) = 0;
    *(unsigned int *)((int)new_link + 0x83e) = 0;
    *(unsigned int *)((int)new_link + 0x842) = 0;
    *(unsigned int *)((int)new_link + 0x846) = 0;
    *(unsigned int *)((int)new_link + 0x84a) = 0;
    *(unsigned int *)((int)new_link + 0x84e) = 0;
    *(unsigned int *)((int)new_link + 0x852) = 0;
    *(unsigned int *)((int)new_link + 0x856) = 0;
    *(unsigned int *)((int)new_link + 0x85a) = 0;
    *(unsigned int *)((int)new_link + 0x7fa) = 0;
    *(unsigned int *)((int)new_link + 0x83a) = 0xffffff;
    *(unsigned int *)((int)new_link + 0x7ea) = 1;
    *(unsigned int *)((int)new_link + 0x7ee) = 1;
    *(unsigned int *)((int)new_link + 0x876) = main_window;
    *(HANDLE *)((int)new_link + 0x86a) = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 1, (LPCSTR)0x0);
    if (*(int *)((int)new_link + 0x86a) == 0) {
        CloseHandle(*(HANDLE *)((int)new_link + 0x8a2));
        CloseHandle(*(HANDLE *)((int)new_link + 0x88e));
        return 0;
    }
    serial_port_choice = 1;
    serial_speed = 0x4b00;
    serial_parity = 0x4e;
    serial_data_bits = 8;
    serial_stop_bits = 1;
    strcpy(&(&link_choice)[0x20], "");
    read_link_settings(&link_choice);
    for (n = 0; n < 5; n = n + 1) {
        *(unsigned int *)(&kept_packet_is_used + n * 0x32) = 0;
    }
    if (register_chat_classes(instance) != 0) {
        result = 1;
    }
    return result;
}
