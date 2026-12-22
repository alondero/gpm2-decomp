// MATCH: exact
// Oracle function at virtual address 0x00509d50.

#define _CRTIMP
#include <windows.h>

extern int network_mode;
extern char game_folder[];

int sprintf();
void send_file();
void send_packet();

void FUN_00509d50(int param_1, int param_2, int param_3, void *param_4, int param_5)
{
    struct {
        int fd;
        char *copy;
        char path[100];
    } f;

    if (network_mode == 0x63 || network_mode == 1) {
        sprintf(f.path, "%s\\DataFile.tmp", game_folder);
        f.fd = _lcreat(f.path, 0);
        _lwrite(f.fd, (char *)&param_3, 4);
        _lwrite(f.fd, param_4, param_5);
        _lclose(f.fd);
        send_file(param_1, f.path, param_2);
    } else {
        f.copy = (char *)malloc(param_5 + 4);
        if (f.copy != 0) {
            *(int *)f.copy = param_3;
            memcpy(f.copy + 4, param_4, param_5);
            param_5 += 4;
            send_packet(param_2, 0, param_1, 0, f.copy, param_5);
            free(f.copy);
        }
    }
}
