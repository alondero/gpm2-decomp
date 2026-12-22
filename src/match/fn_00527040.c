// MATCH: exact
// Oracle function at virtual address 0x00527040.

extern int network_player;
extern int network_mode;
extern short DAT_00645d02;
extern unsigned char session_type;
void FUN_004f5540();
void FUN_004f8bf0();
void FUN_00507e90();
void FUN_00533ba0();

void FUN_00527040()
{
    if (session_type != 0) {
        FUN_004f8bf0();
        FUN_004f5540();
        FUN_00507e90();
        if (network_mode != 0) {
            if (DAT_00645d02 != 5) {
                FUN_00533ba0(network_player);
            }
        }
    }
}
