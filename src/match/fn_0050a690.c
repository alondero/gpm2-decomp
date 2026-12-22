// MATCH: exact
// Oracle function at virtual address 0x0050a690.

extern int network_mode;
extern unsigned char session_type;
int FUN_005025b0();
int FUN_00502670();
int FUN_00506b90();
int FUN_00507e90();

void __stdcall FUN_0050a690(int param_1, int param_2, int param_3, int param_4)
{
    int aa[6];

    if (network_mode != 0) {
        if (session_type != 0) {
            aa[4] = 0x75;
            FUN_00506b90(0xfe, 0, aa, FUN_00502670);
        } else {
            FUN_00507e90();
            FUN_005025b0();
        }
    }
}
