// MATCH: exact
// Oracle function at virtual address 0x00538510.

struct Fun00538510Vtbl {
    int unused[26];
    int (__stdcall *send)(void *, int, int, int, char *, int);
};

struct Fun00538510Object {
    struct Fun00538510Vtbl *vtbl;
};

extern struct Fun00538510Object *network_game;
void no_action();
__declspec(dllimport) void __stdcall Sleep(int);

int FUN_00538510(int a, int b, int c, char *packet, int size)
{
    struct {
        int retries;
        int result;
    } s;

    s.result = 0x80004005;
    s.retries = 10;
    if ((unsigned char)packet[0] == 3) {
        no_action("Sending '3'");
        s.result++;
    }
    if (network_game != 0) {
        while (s.result < 0 && s.retries != 0) {
            s.result = network_game->vtbl->send(network_game, a, b, c, packet, size);
            s.retries--;
            if (s.result < 0) {
                no_action("Send failed - dplay:365");
                Sleep(0xc8);
            }
        }
    }
    return s.result;
}
