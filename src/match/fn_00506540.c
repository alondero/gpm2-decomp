// MATCH: exact
// Oracle function at virtual address 0x00506540.

extern unsigned char link_players[];
extern int DAT_0057b2da;
extern int network_player[];
extern int network_players[];
extern int DAT_0071b964;
extern int DAT_0071b968;
extern unsigned char DAT_0071b970;
extern int DAT_0071ba68;
int sprintf();
int strlen();
int strcat();
void send_packet();
void activate_window();
__declspec(dllimport) int __stdcall SendMessageA(int handle, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall MessageBeep(int type);

void FUN_00506540(void)
{
    int target;
    struct rest {
        int len;
        char temp[200];
        char buf[200];
    } f;

    sprintf(f.buf, (int)&DAT_0071ba68, link_players + network_player[0] * 34 + 4);
    f.len = strlen(f.buf);
    *(short *)f.temp = 0xc7;
    f.len += SendMessageA(DAT_0057b2da, 0xc4, 0, (int)f.temp);
    strcat(f.buf, f.temp);
    f.buf[f.len] = 0;
    for (target = 0; !(target >= network_players[0]); target++) {
        if (target == network_player[0] || ((1 << target) & DAT_0071b970) != 0) {
            send_packet(0, 1, target, 0, (int)f.buf);
        }
    }
    if (DAT_0071b968 != 0) {
        MessageBeep(0);
    }
    if (DAT_0071b964 != 0) {
        activate_window(0);
    }
}
