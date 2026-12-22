// MATCH: exact
// Oracle function at virtual address 0x005270a0.

extern int network_mode;
extern short DAT_00645d02;
extern unsigned char session_type;
void FUN_004f55b0();
void FUN_004f8c20();
void FUN_00533b50();

void FUN_005270a0()
{
    if (session_type != 0) {
        FUN_004f8c20();
        FUN_004f55b0();
        if (network_mode != 0) {
            if (DAT_00645d02 != 5) {
                FUN_00533b50();
            }
        }
    }
}
