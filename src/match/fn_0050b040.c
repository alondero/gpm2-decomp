// MATCH: exact
// Oracle function at virtual address 0x0050b040.

extern int network_player;
extern int network_mode;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
int send_packet();

void FUN_0050b040(int param_1)
{
    int pp;

    if (network_mode != 0 && network_player == 0 && DAT_0067db2b != param_1 && (DAT_0066e508 & 8) == 0) {
        pp = param_1;
        send_packet(0x88, 0, 0xfe, 0, &pp, 4);
    }
    DAT_0067db2b = param_1;
}
