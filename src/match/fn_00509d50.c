// MATCH: exact
// Oracle function at virtual address 0x00509d50.

#define _CRTIMP
#include <windows.h>

extern int network_mode;
extern char game_folder[];

int sprintf();
void send_file();
void send_packet();

void FUN_00509d50(int target, int type, int buffer_2, void *buffer, int size)
{
    struct {
        int fd;
        char *copy;
        char path[100];
    } f;

    if (network_mode == 0x63 || network_mode == 1) {
        sprintf(f.path, "%s\\DataFile.tmp", game_folder);
        f.fd = _lcreat(f.path, 0);
        _lwrite(f.fd, (char *)&buffer_2, 4);
        _lwrite(f.fd, buffer, size);
        _lclose(f.fd);
        send_file(target, f.path, type);
    } else {
        f.copy = (char *)malloc(size + 4);
        if (f.copy != 0) {
            *(int *)f.copy = buffer_2;
            memcpy(f.copy + 4, buffer, size);
            size += 4;
            send_packet(type, 0, target, 0, f.copy, size);
            free(f.copy);
        }
    }
}
