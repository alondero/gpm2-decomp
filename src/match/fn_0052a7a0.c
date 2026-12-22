// MATCH: exact
// Oracle function at virtual address 0x0052a7a0.

extern int network_player;
extern int network_mode;
extern short DAT_0067d9d6;
extern int active_control;
int send_packet();
void FUN_00519760();
void FUN_0052bcb0();

void FUN_0052a7a0()
{
    int aa[2];

    if (active_control != 0) {
        if (network_mode != 0) {
            aa[0] = 6;
            aa[1] = 0;
            send_packet(0x1d, 0, 0xfe, 0, aa, 8);
        }
        if (DAT_0067d9d6 != 0) {
            if (network_mode != 0 && network_player != 0) {
                DAT_0067d9d6 = 0;
            }
            FUN_0052bcb0();
        } else {
            FUN_00519760();
        }
    }
}
