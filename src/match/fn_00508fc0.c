// MATCH: exact
// Oracle function at virtual address 0x00508fc0.

extern int network_mode;
extern char DAT_0057b4a0[];
int memcpy();
int FUN_00509060();
int send_packet();

void FUN_00508fc0(int param_1, int param_2, int param_3, int param_4)
{
    if (network_mode == 0x63 || network_mode == 1) {
        DAT_0057b4a0[0] = param_1;
        memcpy(&DAT_0057b4a0[1], param_2, param_3);
        if (param_4 != 0) {
            FUN_00509060(6, param_3 + 1);
        } else {
            FUN_00509060(5, param_3 + 1);
        }
    } else {
        send_packet(param_1, 0, 0xfe, 0, param_2, param_3);
    }
}
