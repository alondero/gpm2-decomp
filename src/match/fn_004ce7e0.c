// MATCH: exact
// Oracle function at virtual address 0x004ce7e0.

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char DAT_00719944;
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004ce860(void);
int FUN_004cf1b0(void);

void FUN_004ce7e0(void)
{
    if ((network_mode != 0) && (network_player == 0)) {
    }
    if (network_mode != 0) {
    }
    FUN_0044e0e0(FUN_004ce860, FUN_004cf1b0, FUN_00407550);
    FUN_0044e240(0, &DAT_00719944, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044ead0(0);
}
