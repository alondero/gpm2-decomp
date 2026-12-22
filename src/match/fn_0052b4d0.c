// MATCH: exact
// Oracle function at virtual address 0x0052b4d0.

extern int network_player;
extern int network_mode;
extern short focus_car;
extern int DAT_0069c994;
void FUN_0044ead0();
void FUN_00509e50();
int send_packet();

void FUN_0052b4d0(int param_1)
{
    int aa[3];

    DAT_0069c994 = param_1;
    if (network_mode != 0 && network_player != 0) {
        focus_car = DAT_0069c994;
        FUN_00509e50(0x7f02);
        aa[0] = 7;
        aa[1] = 0xb;
        aa[2] = (unsigned char)focus_car;
        send_packet(0x1d, 0, 0xfc, 0, aa, 0xc);
    } else {
        FUN_0044ead0(0);
    }
}
