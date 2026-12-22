// MATCH: exact
// Oracle function at virtual address 0x00504ca0.

extern int network_mode;
extern int DAT_006dc700[];
extern int DAT_0071b944;
int FUN_005066c0();
int send_packet();

int FUN_00504ca0()
{
    FUN_005066c0();
    if (network_mode != 0) {
        send_packet(0x12, 0, 0xfe, 0, DAT_006dc700, 1);
    }
    DAT_0071b944 = 0;
    return 1;
}
